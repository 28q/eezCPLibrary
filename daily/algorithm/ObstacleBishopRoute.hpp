#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ObstacleBishopRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ObstacleBishopRoute.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"

namespace eez::daily::board {
struct BishopRoute {
    int moves;
    std::uint32_t ways;
    std::vector<Cell> stops;
};
inline std::optional<BishopRoute> obstacle_bishop_route(const Bits &g, Cell a, Cell b,
                                                        std::uint32_t mod = 1000000007) {
    detail::MazeCells board(g);
    int st = board.open(a), ed = board.open(b), n = static_cast<int>(board.cells.size());
    if (!mod)
        throw std::invalid_argument("positive modulus required");
    std::vector<std::array<int, 2>> id(n);
    std::vector<std::vector<int>> seg[2];
    for (int u = 0; u < n; ++u) {
        auto [r, c] = board.cells[u];
        for (int d = 0; d < 2; ++d) {
            int y = c + (d ? 1 : -1),
                prev = r > 0 && y >= 0 && y < board.w ? board.index[(r - 1) * board.w + y] : -1;
            if (prev == -1) {
                id[u][d] = static_cast<int>(seg[d].size());
                seg[d].emplace_back();
            } else
                id[u][d] = id[prev][d];
            seg[d][id[u][d]].push_back(u);
        }
    }
    std::vector<int> dist(n, -1), parent(n, -1), q{st}, slevel[2];
    std::vector<std::uint32_t> ways(n), sw[2];
    for (int d = 0; d < 2; ++d) {
        slevel[d].assign(seg[d].size(), -1);
        sw[d].resize(seg[d].size());
    }
    dist[st] = 0;
    ways[st] = 1 % mod;
    for (std::size_t at = 0; at < q.size();) {
        auto e = q.size();
        std::vector<std::pair<int, int>> live;
        for (auto k = at; k < e; ++k) {
            int u = q[k];
            for (int d = 0; d < 2; ++d) {
                int x = id[u][d];
                if (slevel[d][x] < 0) {
                    slevel[d][x] = dist[u];
                    live.emplace_back(d, x);
                }
                if (slevel[d][x] == dist[u])
                    sw[d][x] = (std::uint64_t(sw[d][x]) + ways[u]) % mod;
            }
        }
        for (auto [d, x] : live) {
            int rep = -1;
            for (int v : seg[d][x])
                if (dist[v] == slevel[d][x]) {
                    rep = v;
                    break;
                }
            for (int v : seg[d][x]) {
                if (dist[v] < 0) {
                    dist[v] = slevel[d][x] + 1;
                    parent[v] = rep;
                    q.push_back(v);
                }
                if (dist[v] == slevel[d][x] + 1)
                    ways[v] = (std::uint64_t(ways[v]) + sw[d][x]) % mod;
            }
        }
        at = e;
    }
    if (dist[ed] < 0)
        return std::nullopt;
    BishopRoute result{dist[ed], ways[ed], {}};
    for (int x = ed; x >= 0; x = parent[x])
        result.stops.push_back(board.cells[x]);
    std::reverse(result.stops.begin(), result.stops.end());
    return result;
}
} // namespace eez::daily::board
