#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseForbiddenCourseMenu.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseForbiddenCourseMenu.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SparseCourseMenuPlan {
    std::uint64_t cost;
    std::vector<std::size_t> dishes;
};
inline std::optional<SparseCourseMenuPlan>
sparse_forbidden_course_menu(std::span<const std::vector<std::uint32_t>> prices,
                             std::span<const std::vector<std::pair<std::size_t, std::size_t>>> forbidden) {
    using U = std::uint64_t;
    auto levels = prices.size();
    if (levels > 100000 || forbidden.size() != (levels ? levels - 1 : 0))
        throw std::invalid_argument("stage count");
    if (!levels)
        return SparseCourseMenuPlan{0, {}};
    auto inf = std::numeric_limits<U>::max();
    std::vector<U> d(prices[0].begin(), prices[0].end());
    std::vector<std::vector<std::size_t>> prev(levels);
    for (std::size_t t = 1; t < levels; ++t) {
        auto n = prices[t].size();
        std::vector<std::vector<std::size_t>> blocked(n);
        for (auto [x, y] : forbidden[t - 1]) {
            if (x >= d.size() || y >= n)
                throw std::out_of_range("menu pair");
            blocked[y].push_back(x);
        }
        std::vector<std::size_t> order, mark(d.size(), n);
        for (std::size_t i = 0; i < d.size(); ++i)
            if (d[i] != inf)
                order.push_back(i);
        std::sort(order.begin(), order.end(), [&](auto i, auto j) { return d[i] < d[j]; });
        std::vector<U> e(n, inf);
        prev[t].resize(n);
        for (std::size_t j = 0; j < n; ++j) {
            for (auto x : blocked[j])
                mark[x] = j;
            for (auto x : order)
                if (mark[x] != j) {
                    prev[t][j] = x;
                    e[j] = d[x] + prices[t][j];
                    break;
                }
        }
        d.swap(e);
    }
    auto it = std::min_element(d.begin(), d.end());
    if (it == d.end() || *it == inf)
        return std::nullopt;
    SparseCourseMenuPlan z{*it, std::vector<std::size_t>(levels)};
    z.dishes.back() = static_cast<std::size_t>(it - d.begin());
    for (auto t = levels - 1; t > 0; --t)
        z.dishes[t - 1] = prev[t][z.dishes[t]];
    return z;
}
} // namespace eez::daily
