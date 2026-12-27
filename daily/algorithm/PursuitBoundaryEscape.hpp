#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PursuitBoundaryEscape.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PursuitBoundaryEscape.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
namespace eez::daily::board {
inline std::optional<std::string> pursuit_boundary_escape(const Bits &terrain, Cell runner,
                                                          const std::vector<Cell> &pursuers) {
    detail::MazeCells b(terrain);
    int st = b.open(runner), n = b.cells.size();
    std::vector<int> arrival(n, std::numeric_limits<int>::max()), q, dist(n, -1), par(n, -1);
    for (auto p : pursuers) {
        int u = b.open(p);
        if (arrival[u]) {
            arrival[u] = 0;
            q.push_back(u);
        }
    }
    for (size_t k = 0; k < q.size(); ++k) {
        int u = q[k];
        for (int v : b.to[u])
            if (v >= 0 && arrival[v] == std::numeric_limits<int>::max()) {
                arrival[v] = arrival[u] + 1;
                q.push_back(v);
            }
    }
    if (arrival[st] == 0)
        return std::nullopt;
    q = {st};
    dist[st] = 0;
    std::vector<char> ch(n);
    for (size_t k = 0; k < q.size(); ++k) {
        int u = q[k];
        auto [r, c] = b.cells[u];
        if (r == 0 || c == 0 || r == b.h - 1 || c == b.w - 1) {
            std::string z;
            for (; par[u] >= 0; u = par[u])
                z += ch[u];
            std::reverse(z.begin(), z.end());
            return z;
        }
        for (int d = 0; d < 4; ++d) {
            int v = b.to[u][d];
            if (v >= 0 && dist[v] < 0 && dist[u] + 1 < arrival[v]) {
                dist[v] = dist[u] + 1;
                par[v] = u;
                ch[v] = "URDL"[d];
                q.push_back(v);
            }
        }
    }
    return std::nullopt;
}
} // namespace eez::daily::board
