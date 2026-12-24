#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnQueensReposition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnQueensReposition.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct QueenReposition {
    std::uint64_t cost;
    std::vector<int> row;
};
// One queen per column, can move vertically to any permitted cell, cost once if row changes. N<=13.
inline std::optional<QueenReposition> column_queens_reposition(const std::vector<int> &initial,
                                                               const Bits &allowed,
                                                               const std::vector<std::uint32_t> &costs = {}) {
    auto [h, n] = detail::bits(allowed);
    if (n != h || n > 13 || initial.size() != static_cast<std::size_t>(n) ||
        (!costs.empty() && costs.size() != initial.size()))
        throw std::invalid_argument("queens board contract");
    for (int v : initial)
        if (v < 0 || v >= n)
            throw std::invalid_argument("original queen row");
    std::vector<int> path(n);
    std::optional<QueenReposition> best;
    auto dfs = [&](auto &&self, int c, unsigned rows, unsigned d1, unsigned d2, std::uint64_t cost) -> void {
        if (best && cost >= best->cost)
            return;
        if (c == n) {
            best = QueenReposition{cost, path};
            return;
        }
        for (int r = 0; r < n; ++r) {
            if (allowed[r][c] != '1')
                continue;
            unsigned u = 1U << r, a = 1U << (c + r), b = 1U << (c + n - 1 - r);
            if ((rows & u) || (d1 & a) || (d2 & b))
                continue;
            path[c] = r;
            self(self, c + 1, rows | u, d1 | a, d2 | b,
                 cost + (r == initial[c] ? 0ULL : (costs.empty() ? 1ULL : costs[c])));
        }
    };
    dfs(dfs, 0, 0, 0, 0, 0);
    return best;
}
} // namespace eez::daily::board
