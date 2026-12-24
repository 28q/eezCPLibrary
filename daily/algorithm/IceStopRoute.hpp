#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IceStopRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IceStopRoute.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
#include <tuple>
namespace eez::daily::board {
struct IceRoute {
    std::int64_t distance;
    std::string commands;
};
// A direction moves until the last free cell before a wall; target must be a stop.
inline std::optional<IceRoute> ice_stop_route(const Bits &field, Cell start, Cell goal) {
    detail::MazeCells g(field);
    int s = g.open(start), t = g.open(goal);
    auto stop = g.to;
    for (int i = 0; i < g.h; ++i)
        for (int j = 0; j < g.w;) {
            if (field[i][j] == '#') {
                ++j;
                continue;
            }
            int l = j;
            while (j < g.w && field[i][j] == '.')
                ++j;
            for (int c = l; c < j; ++c) {
                int x = g.index[i * g.w + c];
                stop[x][3] = g.index[i * g.w + l];
                stop[x][1] = g.index[i * g.w + j - 1];
            }
        }
    for (int j = 0; j < g.w; ++j)
        for (int i = 0; i < g.h;) {
            if (field[i][j] == '#') {
                ++i;
                continue;
            }
            int t_ = i;
            while (i < g.h && field[i][j] == '.')
                ++i;
            for (int r = t_; r < i; ++r) {
                int x = g.index[r * g.w + j];
                stop[x][0] = g.index[t_ * g.w + j];
                stop[x][2] = g.index[(i - 1) * g.w + j];
            }
        }
    using D = std::pair<std::int64_t, int>;
    using Item = std::pair<D, int>;
    const D inf{INT64_MAX, INT32_MAX};
    std::vector<D> dist(g.cells.size(), inf);
    std::vector<std::pair<int, int>> par(g.cells.size(), {-1, -1});
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    dist[s] = {0, 0};
    q.emplace(dist[s], s);
    while (!q.empty()) {
        auto [v, x] = q.top();
        q.pop();
        if (v != dist[x])
            continue;
        if (x == t)
            break;
        for (int d = 0; d < 4; ++d) {
            int y = stop[x][d];
            if (y == x)
                continue;
            auto a = g.cells[x], b = g.cells[y];
            D n{v.first + std::abs(a.r - b.r) + std::abs(a.c - b.c), v.second + 1};
            if (n < dist[y]) {
                dist[y] = n;
                par[y] = {x, d};
                q.emplace(n, y);
            }
        }
    }
    if (dist[t] == inf)
        return {};
    std::string seq;
    for (int x = t; x != s; x = par[x].first)
        seq.push_back("URDL"[par[x].second]);
    std::reverse(seq.begin(), seq.end());
    return IceRoute{dist[t].first, std::move(seq)};
}
} // namespace eez::daily::board
