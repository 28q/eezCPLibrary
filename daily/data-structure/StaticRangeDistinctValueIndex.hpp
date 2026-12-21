#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticRangeDistinctValueIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeDistinctValueIndex.hpp.html
#include "StaticBitVector.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class StaticRangeDistinctValueIndex {
public:
    using Key = std::int64_t;
    struct Hit {
        Key value;
        std::size_t first;
        friend bool operator==(const Hit&,const Hit&) = default;
    };

private:
    using I = std::uint32_t;
    using Range = std::pair<std::size_t,std::size_t>;
    struct Record { I code,previous,original; };
    struct Level { StaticBitVector bits; std::size_t zeros; };
    struct Predecessors {
        std::vector<I> values;
        std::vector<Level> levels;
        bool direct;

        explicit Predecessors(std::span<const Record> items) : direct(items.size() <= 64) {
            values.reserve(items.size());
            for (const auto& p : items) values.push_back(p.previous);
            if (direct) return;
            std::sort(values.begin(),values.end());
            values.erase(std::unique(values.begin(),values.end()),values.end());
            auto width = std::bit_width(values.size()-1);
            if (width == 0) return;
            std::vector<I> code,next(items.size());
            code.reserve(items.size());
            for (const auto& p : items)
                code.push_back(I(std::lower_bound(values.begin(),values.end(),p.previous)-values.begin()));
            std::vector<bool> bits(items.size());
            levels.reserve(width);
            while (width) {
                --width;
                std::size_t zeros = 0;
                for (std::size_t i = 0; i < code.size(); ++i) {
                    bits[i] = ((code[i]>>width)&1) != 0;
                    zeros += !bits[i];
                }
                levels.push_back({StaticBitVector(bits),zeros});
                std::size_t a = 0,b = zeros;
                for (std::size_t i = 0; i < code.size(); ++i) next[bits[i] ? b++ : a++] = code[i];
                code.swap(next);
            }
        }

        std::size_t count(Range range,std::size_t original_left) const {
            auto [l,r] = range;
            if (direct) {
                std::size_t n = 0;
                for (; l < r; ++l) n += values[l] <= original_left;
                return n;
            }
            const auto cut = std::size_t(std::upper_bound(values.begin(),values.end(),original_left)-values.begin());
            if (cut == 0) return 0;
            if (cut == values.size()) return r-l;
            std::size_t total = 0,bit = levels.size();
            for (const auto& level : levels) {
                const auto a = level.bits.rank(l),b = level.bits.rank(r);
                if ((cut >> --bit)&1) {
                    total += (r-b)-(l-a);
                    l = level.zeros+a;
                    r = level.zeros+b;
                } else { l -= a; r -= b; }
            }
            return total;
        }
    };
    struct Node {
        std::size_t left,right;
        Level split;
        Predecessors prev;
    };
    static constexpr auto leaf = std::numeric_limits<std::size_t>::max();
    std::vector<Key> keys_;
    std::vector<I> order_;
    std::vector<Node> nodes_;
    std::size_t root_ = leaf;

    std::size_t build(std::span<Record> a,std::span<Record> scratch,std::size_t lo,std::size_t hi) {
        if (hi-lo <= 1) return leaf;
        const auto m = lo+(hi-lo)/2;
        std::vector<bool> bits(a.size());
        std::size_t zeros = 0;
        for (std::size_t i = 0; i < a.size(); ++i) {
            bits[i] = a[i].code >= m;
            zeros += !bits[i];
        }
        const auto id = nodes_.size();
        nodes_.push_back({leaf,leaf,{StaticBitVector(bits),zeros},Predecessors(a)});
        std::size_t l = 0,r = zeros;
        for (std::size_t i = 0; i < a.size(); ++i) scratch[bits[i] ? r++ : l++] = a[i];
        std::copy(scratch.begin(),scratch.end(),a.begin());
        const auto x = build(a.first(zeros),scratch.first(zeros),lo,m);
        const auto y = build(a.subspan(zeros),scratch.subspan(zeros),m,hi);
        nodes_[id].left = x;
        nodes_[id].right = y;
        return id;
    }
    static std::pair<Range,Range> split(const Level& z,Range q) {
        const auto [l,r] = q;
        const auto a = z.bits.rank(l),b = z.bits.rank(r);
        return {{l-a,r-b},{a,b}};
    }
    std::size_t mass(std::size_t node,Range range,std::size_t l) const {
        if (range.first == range.second) return 0;
        return node == leaf ? 1 : nodes_[node].prev.count(range,l);
    }
    void check(std::size_t l,std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("distinct value range");
    }
    std::size_t below(std::size_t l,std::size_t r,std::size_t bound) const {
        if (!bound || l == r) return 0;
        if (bound >= keys_.size()) return mass(root_,{l,r},l);
        auto node = root_;
        Range q{l,r};
        std::size_t lo = 0,hi = keys_.size(),ans = 0;
        while (node != leaf) {
            const auto m = lo+(hi-lo)/2;
            const auto& p = nodes_[node];
            const auto [a,b] = split(p.split,q);
            if (bound <= m) { node = p.left; q = a; hi = m; }
            else { ans += mass(p.left,a,l); node = p.right; q = b; lo = m; }
        }
        return ans+(lo < bound && q.first != q.second);
    }

public:
    explicit StaticRangeDistinctValueIndex(std::span<const Key> a) {
        if (a.size() > std::numeric_limits<I>::max()) throw std::length_error("distinct value array");
        keys_.assign(a.begin(),a.end());
        std::sort(keys_.begin(),keys_.end());
        keys_.erase(std::unique(keys_.begin(),keys_.end()),keys_.end());
        std::vector<Record> items;
        std::vector<I> prev(keys_.size());
        items.reserve(a.size());
        for (std::size_t i = 0; i < a.size(); ++i) {
            const auto code = I(std::lower_bound(keys_.begin(),keys_.end(),a[i])-keys_.begin());
            items.push_back({code,prev[code],I(i)});
            prev[code] = I(i+1);
        }
        std::vector<Record> scratch(items.size());
        if (!keys_.empty()) nodes_.reserve(keys_.size()-1);
        root_ = build(items,scratch,0,keys_.size());
        order_.reserve(a.size());
        for (const auto x : items) order_.push_back(x.original);
    }
    std::size_t size() const { return order_.size(); }
    std::size_t count(std::size_t l,std::size_t r) const {
        check(l,r);
        return mass(root_,{l,r},l);
    }
    std::size_t count_less(std::size_t l,std::size_t r,Key key) const {
        check(l,r);
        return below(l,r,std::size_t(std::lower_bound(keys_.begin(),keys_.end(),key)-keys_.begin()));
    }
    std::size_t count_band(std::size_t l,std::size_t r,Key low,Key high) const {
        check(l,r);
        if (low > high) return 0;
        return below(l,r,std::size_t(std::upper_bound(keys_.begin(),keys_.end(),high)-keys_.begin()))
            -below(l,r,std::size_t(std::lower_bound(keys_.begin(),keys_.end(),low)-keys_.begin()));
    }
    std::optional<Hit> kth(std::size_t l,std::size_t r,std::size_t k) const {
        check(l,r);
        if (k >= mass(root_,{l,r},l)) return std::nullopt;
        auto node = root_;
        Range q{l,r};
        std::size_t lo = 0,hi = keys_.size(),offset = 0;
        while (node != leaf) {
            const auto m = lo+(hi-lo)/2;
            const auto& p = nodes_[node];
            const auto [a,b] = split(p.split,q);
            const auto left = mass(p.left,a,l);
            if (k < left) { node = p.left; q = a; hi = m; }
            else { k -= left; node = p.right; q = b; lo = m; offset += p.split.zeros; }
        }
        return Hit{keys_[lo],order_[offset+q.first]};
    }
};

}  // namespace eez::daily
