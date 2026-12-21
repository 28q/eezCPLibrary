#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalAssignMap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalAssignMap.hpp.html
#include <cassert>
#include <concepts>
#include <functional>
#include <iterator>
#include <map>
#include <utility>

namespace eez::daily {

// Store only points where the value changes.
template<std::integral Int, class T, class Equal = std::equal_to<T>>
class IntervalAssignMap {
    T initial_;
    std::map<Int, T> changes_;
    [[no_unique_address]] Equal equal_;

    T before(typename std::map<Int, T>::const_iterator it) const {
        return it == changes_.begin() ? initial_ : std::prev(it)->second;
    }

public:
    explicit IntervalAssignMap(T initial, Equal eq = Equal{})
        : initial_(std::move(initial)), equal_(std::move(eq)) {}

    T get(Int x) const { return before(changes_.upper_bound(x)); }
    const std::map<Int, T>& changes() const { return changes_; }

    void assign(Int l, Int r, T value) {
        assert(l <= r);
        if (l == r) return;
        auto first = changes_.lower_bound(l), last = changes_.upper_bound(r);
        const T left = before(first), right = before(last);
        auto hint = changes_.erase(first, last);
        if (!equal_(value, right)) hint = changes_.emplace_hint(hint, r, right);
        if (!equal_(left, value)) changes_.emplace_hint(hint, l, std::move(value));
    }
};

} // namespace eez::daily
