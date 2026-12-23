#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalExtremumOverwrite.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalExtremumOverwrite.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <numeric>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace eez::daily {
namespace interval_extremum_overwrite_detail {
using Plan = std::vector<std::pair<std::size_t, std::size_t>>;
template<class Sequence, class Before>
inline std::optional<Plan> solve(const Sequence& p, const Sequence& q, Before before) {
    const std::size_t n = p.size();
    if (n != q.size()) return std::nullopt;
    for (std::size_t i = 0; i < n; ++i) if (before(q[i], p[i])) return std::nullopt;
    std::vector<std::size_t> src(n), dst(n);
    std::iota(src.begin(), src.end(), std::size_t{0});
    std::iota(dst.begin(), dst.end(), std::size_t{0});
    auto sort_by = [&](auto& order, const auto& values) {
        std::sort(order.begin(), order.end(), [&](std::size_t i, std::size_t j) {
            if (before(values[i], values[j])) return true;
            if (before(values[j], values[i])) return false;
            return i < j;
        });
    };
    sort_by(src, p);
    sort_by(dst, q);
    // At value x, the cells between successive walls satisfy p[i] <= x <= q[i]
    // (all inequalities reversed for set-to-min). n is the permanent right wall.
    std::set<std::size_t> wall;
    for (auto i : src) wall.insert(i);
    wall.insert(n);
    Plan answer;
    std::size_t a = 0, b = 0;
    while (b < n) {
        const auto& x = q[dst[b]];
        while (a < n && before(p[src[a]], x)) wall.erase(src[a++]);
        const auto src_first = src.begin() + a;
        while (a < n && !before(x, p[src[a]])) wall.erase(src[a++]);
        const auto src_last = src.begin() + a;  // positions of the original x, sorted
        auto end = b;
        while (end < n && !before(x, q[dst[end]])) ++end;
        std::size_t last_wall = 0;
        for (auto j = b; j < end; ++j) {
            const auto i = dst[j];
            if (!before(p[i], x)) continue;  // already equal
            const auto hi = wall.lower_bound(i);  // i itself is not a wall
            if (*hi != last_wall) {
                const auto lo = hi == wall.begin() ? 0 : *std::prev(hi) + 1;
                const auto seed = std::lower_bound(src_first, src_last, lo);
                if (seed == src_last || *seed >= *hi) return std::nullopt;
                answer.emplace_back(std::min(i, *seed), std::max(i, *seed) + 1);
                last_wall = *hi;
            } else {
                answer.back().second = std::max(answer.back().second, i + 1);
            }
        }
        while (b < end) wall.insert(dst[b++]);
    }
    return answer;
}
} // namespace interval_extremum_overwrite_detail

// Each [l,r) is overwritten by its CURRENT maximum. The number of intervals is minimal.
template<class Sequence>
inline auto interval_set_to_max_plan(const Sequence& p, const Sequence& q) {
    return interval_extremum_overwrite_detail::solve(p, q, std::less<>{});
}
// The dual uses one comparison direction; no negation or numeric sentinel is needed.
template<class Sequence>
inline auto interval_set_to_min_plan(const Sequence& p, const Sequence& q) {
    return interval_extremum_overwrite_detail::solve(p, q, std::greater<>{});
}
} // namespace eez::daily
