#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualChecklist.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualChecklist.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <optional>
#include <utility>
namespace eez::daily {
struct OrderedChecklistVisit {
    int stream, index;
};
struct OrderedChecklistRoute {
    std::uint64_t cost;
    std::vector<OrderedChecklistVisit> visits;
};
// Visit each checkpoint exactly once, preserving the orders of A and B; start and end in A.
// Travel costs are squared Euclidean distances.
inline std::optional<OrderedChecklistRoute>
ordered_dual_checklist(std::span<const std::pair<int, int>> a, std::span<const std::pair<int, int>> b,
                       std::size_t budget = 5000000) {
    using namespace transport_detail;
    check(!a.empty() && budget > 0);
    const int n = size(a.size()), m = size(b.size());
    for (auto s : {a, b})
        for (auto [x, y] : s)
            check(x >= -1000000 && x <= 1000000 && y >= -1000000 && y <= 1000000);
    if (n == 1 && m)
        return std::nullopt;
    if (std::size_t(n) + std::size_t(m) > 1000000 || std::size_t(n) > budget / (std::size_t(m) + 1))
        throw std::length_error("checklist state budget");
    auto dist = [](std::pair<int, int> a, std::pair<int, int> b) {
        auto x = std::int64_t(a.first) - b.first, y = std::int64_t(a.second) - b.second;
        return U(x * x + y * y);
    };
    struct Cell {
        std::array<U, 2> cost{~U(0), ~U(0)};
        std::array<int, 2> prev{-1, -1};
    };
    std::vector<Cell> dp(std::size_t(n) * (std::size_t(m) + 1));
    auto at = [&](int i, int j) -> Cell & { return dp[std::size_t(i - 1) * (std::size_t(m) + 1) + j]; };
    at(1, 0).cost[0] = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
            for (int last = 0; last < 2; ++last) {
                const auto base = at(i, j).cost[last];
                if (base == ~U(0))
                    continue;
                const auto from = last ? b[j - 1] : a[i - 1];
                auto relax = [&](int u, int v, int k, U w) {
                    Cell &c = at(u, v);
                    if (base + w < c.cost[k]) {
                        c.cost[k] = base + w;
                        c.prev[k] = last;
                    }
                };
                if (i < n)
                    relax(i + 1, j, 0, dist(from, a[i]));
                if (j < m)
                    relax(i, j + 1, 1, dist(from, b[j]));
            }
    if (at(n, m).cost[0] == ~U(0))
        return std::nullopt;
    OrderedChecklistRoute ans{at(n, m).cost[0], {}};
    int i = n, j = m, last = 0;
    for (;;) {
        ans.visits.push_back({last, last ? j - 1 : i - 1});
        int p = at(i, j).prev[last];
        if (p < 0)
            break;
        if (last)
            --j;
        else
            --i;
        last = p;
    }
    std::reverse(ans.visits.begin(), ans.visits.end());
    return ans;
}
} // namespace eez::daily
