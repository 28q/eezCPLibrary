#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalSet.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalSet.hpp.html
#include <cassert>
#include <concepts>
#include <iterator>
#include <map>
#include <optional>
#include <utility>

namespace eez::daily {

template<std::integral Int>
class IntervalSet {
    // Maximal nonempty, disjoint, non-adjacent half-open components.
    std::map<Int, Int> ranges_;

public:
    const std::map<Int, Int>& intervals() const noexcept { return ranges_; }

    std::optional<std::pair<Int, Int>> component(Int x) const {
        auto it = ranges_.upper_bound(x);
        if (it == ranges_.begin()) return std::nullopt;
        --it;
        if (x >= it->second) return std::nullopt;
        return std::pair{it->first, it->second};
    }

    bool contains(Int x) const { return component(x).has_value(); }
    bool covers(Int l, Int r) const {
        assert(l <= r);
        const auto c = component(l);
        return l == r || (c && r <= c->second);
    }

    void add(Int l, Int r) {
        assert(l <= r);
        if (l == r) return;
        auto it = ranges_.lower_bound(l);
        if (it != ranges_.begin() && std::prev(it)->second >= l) --it;
        while (it != ranges_.end() && it->first <= r) {
            if (it->first < l) l = it->first;
            if (r < it->second) r = it->second;
            it = ranges_.erase(it);
        }
        ranges_.emplace_hint(it, l, r);
    }

    void erase(Int l, Int r) {
        assert(l <= r);
        if (l == r) return;
        auto it = ranges_.lower_bound(l);
        if (it != ranges_.begin() && std::prev(it)->second > l) --it;
        while (it != ranges_.end() && it->first < r) {
            const auto [a, b] = *it;
            it = ranges_.erase(it);
            if (a < l) ranges_.emplace_hint(it, a, l);
            if (r < b) {
                ranges_.emplace_hint(it, r, b);
                break;
            }
        }
    }
};

} // namespace eez::daily
