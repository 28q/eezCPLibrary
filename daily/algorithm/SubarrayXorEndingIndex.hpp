#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayXorEndingIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayXorEndingIndex.hpp.html
#include "../data-structure/StaticBitVector.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

class SubarrayXorEndingIndex {
public:
    using Key = std::uint64_t;
    struct Witness {
        Key value;
        std::size_t left, right;
        friend bool operator==(const Witness&, const Witness&) = default;
    };
    struct Summary {
        std::uint64_t count = 0;
        std::optional<Witness> minimum, maximum;
        friend bool operator==(const Summary&, const Summary&) = default;
    };

private:
    using Range = std::pair<std::size_t,std::size_t>;
    struct Level { StaticBitVector bits; std::size_t zeros; };
    std::vector<Key> pref_;
    std::vector<Level> levels_;
    std::vector<std::size_t> ord_;  // stable within each equal prefix XOR
    static constexpr auto high = std::numeric_limits<Key>::max();
    static Range starts(std::size_t r, std::size_t min_len, std::size_t max_len) {
        if (min_len > r) return {0,0};
        return {r-std::min(r,max_len),r-min_len+1};
    }
    void validate(std::size_t r, std::size_t min_len, std::size_t max_len) const {
        if (r > size()) throw std::out_of_range("subarray xor end");
        if (!min_len || min_len > max_len) throw std::invalid_argument("subarray xor lengths");
    }
    struct Children { Range zero,one; };
    static Children children(const Level& level, Range range) {
        const auto [l,r] = range;
        const auto a = level.bits.rank(l), b = level.bits.rank(r);
        return {{l-a,r-b},{level.zeros+a,level.zeros+b}};
    }
    static std::size_t length(Range a) { return a.second-a.first; }
    std::size_t below(Range a, Key mask, Key bound) const {
        if (levels_.size() < 64 && (bound >> levels_.size())) return length(a);
        std::size_t count = 0, bit = levels_.size();
        for (const auto& level : levels_) {
            auto [z,o] = children(level,a);
            --bit;
            if ((mask >> bit)&1) std::swap(z,o);
            if ((bound >> bit)&1) { count += length(z); a = o; }
            else a = z;
        }
        return count;
    }
    Range ranks(Range a, Key mask, Key lo, Key hi) const {
        const auto low = below(a,mask,lo);
        return {low,hi == high ? length(a) : below(a,mask,hi+1)};
    }
    Witness select(Range a, std::size_t r, std::size_t k, bool descending) const {
        const auto key = pref_[r], mask = descending ? ~key : key;
        auto bit = levels_.size();
        for (const auto& level : levels_) {
            auto [z,o] = children(level,a);
            if ((mask >> --bit)&1) std::swap(z,o);
            if (k < length(z)) a = z;
            else { k -= length(z); a = o; }
        }
        const auto l = ord_[a.first+k];
        return {pref_[l]^key,l,r};
    }

public:
    explicit SubarrayXorEndingIndex(std::span<const Key> a) {
        if (a.size() > std::numeric_limits<std::uint32_t>::max() ||
            a.size() == std::numeric_limits<std::size_t>::max())
            throw std::length_error("subarray xor array size");
        pref_.resize(a.size()+1);
        Key all = 0;
        for (std::size_t i = 0; i < a.size(); ++i) {
            pref_[i+1] = pref_[i]^a[i];
            all |= pref_[i+1];
        }
        ord_.resize(pref_.size());
        std::iota(ord_.begin(),ord_.end(),std::size_t{0});
        auto width = std::bit_width(all);
        levels_.reserve(width);
        std::vector<bool> bits(ord_.size());
        std::vector<std::size_t> next(ord_.size());
        while (width != 0) {
            --width;
            std::size_t zeros = 0;
            for (std::size_t j = 0; j < ord_.size(); ++j) {
                bits[j] = ((pref_[ord_[j]] >> width)&1) != 0;
                zeros += !bits[j];
            }
            levels_.push_back({StaticBitVector(bits),zeros});
            std::size_t z = 0, o = zeros;
            for (std::size_t j = 0; j < ord_.size(); ++j) next[bits[j] ? o++ : z++] = ord_[j];
            ord_.swap(next);
        }
    }
    std::size_t size() const { return pref_.size()-1; }

    // XOR rank among nonempty windows ending at r, ties by smaller left endpoint.
    std::optional<Witness> kth_ending(std::size_t r, std::size_t min_len, std::size_t max_len,
                                      std::size_t k, bool descending = false) const {
        validate(r,min_len,max_len);
        const auto a = starts(r,min_len,max_len);
        if (k >= length(a)) return std::nullopt;
        return select(a,r,k,descending);
    }
    std::size_t count_ending(std::size_t r, std::size_t min_len, std::size_t max_len,
                             Key lo = 0, Key hi = high) const {
        validate(r,min_len,max_len);
        if (lo > hi) return 0;
        return length(ranks(starts(r,min_len,max_len),pref_[r],lo,hi));
    }
    Summary summarize(std::size_t min_len, std::size_t max_len, Key lo = 0, Key hi = high) const {
        validate(0,min_len,max_len);
        Summary ans;
        if (lo > hi || min_len > size()) return ans;
        const auto first = [](const Witness& x, const Witness& y) {
            return std::tie(x.left,x.right) < std::tie(y.left,y.right);
        };
        for (auto r = min_len; r <= size(); ++r) {
            const auto a = starts(r,min_len,max_len);
            const auto [l,h] = ranks(a,pref_[r],lo,hi);
            if (l == h) continue;
            ans.count += h-l;
            const auto mn = select(a,r,l,false), mx = select(a,r,length(a)-h,true);
            if (!ans.minimum || mn.value < ans.minimum->value ||
                (mn.value == ans.minimum->value && first(mn,*ans.minimum))) ans.minimum = mn;
            if (!ans.maximum || mx.value > ans.maximum->value ||
                (mx.value == ans.maximum->value && first(mx,*ans.maximum))) ans.maximum = mx;
        }
        return ans;
    }
};

}  // namespace eez::daily
