#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicRangeHeavyHitters.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeHeavyHitters.hpp.html
#include "RegisteredFenwick2D.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicRangeHeavyHitters {
public:
    using Key = std::int64_t;
    using Mass = std::uint64_t;
    struct Item {
        Key key;
        Mass weight = 1;
        friend bool operator==(const Item&,const Item&) = default;
    };
    using Registration = std::pair<std::size_t,Key>;

private:
    using Pos = RegisteredFenwick2D<Mass>;
    using Id = Pos::Coord;
    using Entry = std::pair<Id,Mass>;
    struct Summary {
        Mass total = 0;
        std::vector<Entry> votes;  // sorted by compressed key
    };
    std::vector<Item> items_;
    std::vector<Key> keys_;
    std::size_t limit_, base_;
    Pos positions_;
    std::vector<Summary> tree_;

    static std::size_t capacity(std::size_t d) {
        if (d < 2) throw std::invalid_argument("heavy hitter denominator");
        return d-1;
    }
    static std::size_t tree_base(std::size_t n) {
        constexpr auto id_max = std::numeric_limits<Id>::max();
        if (n > id_max) throw std::length_error("heavy hitter positions");
        std::size_t base = 1;
        const auto max_base = std::vector<Summary>().max_size()/2;
        while (base < n) {
            if (base > max_base/2) throw std::length_error("heavy hitter tree");
            base *= 2;
        }
        return base;
    }
    static std::vector<Key> make_keys(std::span<const Item> a,
                                      std::span<const Registration> allowed) {
        std::vector<Key> keys;
        for (const auto& x : a) keys.push_back(x.key);
        for (auto [i,k] : allowed) {
            if (i >= a.size()) throw std::out_of_range("heavy hitter registered position");
            keys.push_back(k);
        }
        std::sort(keys.begin(),keys.end());
        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
        if (keys.size() > std::numeric_limits<Id>::max()) throw std::length_error("heavy hitter keys");
        return keys;
    }
    Id code(Key key) const {
        return Id(std::lower_bound(keys_.begin(),keys_.end(),key)-keys_.begin());
    }
    std::vector<Pos::Point> support(std::span<const Registration> allowed) const {
        std::vector<Pos::Point> p;
        for (std::size_t i = 0; i < items_.size(); ++i) p.emplace_back(Id(i),code(items_[i].key));
        for (auto [i,k] : allowed) p.emplace_back(Id(i),code(k));
        return p;
    }
    void bounds(std::size_t l,std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("heavy hitter range");
    }
    Mass frequency_id(std::size_t l,std::size_t r,Id key) const {
        return positions_.rectangle(Id(l),Id(r),key,key+1);
    }
    static Summary single(Id key,Mass weight) {
        if (!weight) return {};
        return {weight,{{key,weight}}};
    }
    Summary combine(const Summary& a,const Summary& b) const {
        Summary s{a.total+b.total,{}};
        s.votes.reserve(a.votes.size()+b.votes.size());
        auto i = a.votes.begin(), j = b.votes.begin();
        while (i != a.votes.end() || j != b.votes.end()) {
            if (j == b.votes.end() || (i != a.votes.end() && i->first < j->first)) {
                s.votes.push_back(*i++);
            } else if (i == a.votes.end() || j->first < i->first) {
                s.votes.push_back(*j++);
            } else {
                s.votes.emplace_back(i->first,i->second+j->second);
                ++i; ++j;
            }
        }
        if (s.votes.size() > limit_) {
            std::vector<Mass> sorted;
            sorted.reserve(s.votes.size());
            for (auto x : s.votes) sorted.push_back(x.second);
            std::sort(sorted.begin(),sorted.end());
            const auto cut = sorted[sorted.size()-limit_-1];
            for (auto& [k,w] : s.votes) w -= std::min(w,cut);
            std::erase_if(s.votes,[](Entry x) { return x.second == 0; });
        }
        return s;
    }

public:
    explicit DynamicRangeHeavyHitters(std::vector<Item> a,std::size_t max_denominator = 2,
                                      std::span<const Registration> allowed = {})
        : items_(std::move(a)), keys_(make_keys(items_,allowed)), limit_(capacity(max_denominator)),
          base_(tree_base(items_.size())), positions_(support(allowed)), tree_(2*base_) {
        Mass total = 0;
        for (std::size_t i = 0; i < items_.size(); ++i) {
            const auto [key,w] = items_[i];
            if (w > std::numeric_limits<Mass>::max()-total)
                throw std::overflow_error("heavy hitter total mass");
            total += w;
            const auto k = code(key);
            tree_[base_+i] = single(k,w);
            (void)positions_.add(Id(i),k,w);
        }
        for (auto i = base_; i > 1;) { --i; tree_[i] = combine(tree_[2*i],tree_[2*i+1]); }
    }
    std::size_t size() const { return items_.size(); }
    Item get(std::size_t i) const { return items_.at(i); }
    Mass total(std::size_t l,std::size_t r) const {
        bounds(l,r);
        return positions_.rectangle(Id(l),Id(r),0,Id(keys_.size()));
    }
    Mass frequency(std::size_t l,std::size_t r,Key key) const {
        bounds(l,r);
        const auto k = code(key);
        return k == Id(keys_.size()) || keys_[k] != key ? 0 : frequency_id(l,r,k);
    }
    bool set(std::size_t i,Item item) {
        const auto old = items_.at(i);
        if (old == item) return true;
        if (item.weight > std::numeric_limits<Mass>::max()-(tree_[1].total-old.weight)) return false;
        const auto k = code(item.key), j = code(old.key);
        if (k == Id(keys_.size()) || keys_[k] != item.key) return false;
        if (!positions_.add(Id(i),k,0)) return false;

        // Build the replacement path before changing either index.
        std::vector<std::pair<std::size_t,Summary>> edits;
        edits.emplace_back(base_+i,single(k,item.weight));
        for (auto p = (base_+i); p > 1; p /= 2) {
            auto s = p%2 == 0 ? combine(edits.back().second,tree_[p+1])
                               : combine(tree_[p-1],edits.back().second);
            edits.emplace_back(p/2,std::move(s));
        }
        (void)positions_.add(Id(i),j,Mass{0}-old.weight);
        (void)positions_.add(Id(i),k,item.weight);
        for (auto& [p,s] : edits) tree_[p] = std::move(s);
        items_[i] = item;
        return true;
    }
    // Return keys with weight strictly greater than total(l,r) / denominator.
    std::vector<Item> frequent(std::size_t l,std::size_t r,std::size_t denominator = 2) const {
        bounds(l,r);
        if (denominator < 2 || denominator-1 > limit_)
            throw std::invalid_argument("heavy hitter query denominator");
        const auto a = l,b = r;
        Summary s;
        for (l += base_,r += base_; l < r; l /= 2,r /= 2) {
            if (l%2) s = combine(s,tree_[l++]);
            if (r%2) s = combine(s,tree_[--r]);
        }
        std::vector<Item> ans;
        const auto floor = s.total/denominator;
        for (auto [key,_] : s.votes) {
            const auto actual = frequency_id(a,b,key);
            if (actual > floor) ans.push_back({keys_[key],actual});
        }
        return ans;
    }
};

}  // namespace eez::daily
