#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowGridReroute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowGridReroute.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct ArrowChange {
    Cell cell;
    char direction;
};
struct ArrowPlan {
    std::vector<Cell> path;
    std::vector<ArrowChange> changes;
};
// Assign a different arrow on selected floor cells once. Following the final arrows must reach the target.
inline std::optional<ArrowPlan> arrow_grid_reroute(const Bits &field, Cell start, Cell goal) {
    auto [h, w] = detail::shape(field);
    for (auto const &row : field)
        for (auto ch : row)
            if (ch != '#' && ch != 'U' && ch != 'R' && ch != 'D' && ch != 'L')
                throw std::invalid_argument("invalid floor arrow");
    auto ok = [&](Cell p) { return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && field[p.r][p.c] != '#'; };
    if (!ok(start) || !ok(goal))
        throw std::invalid_argument("invalid arrow endpoints");
    auto id = [&](Cell p) { return p.r * w + p.c; };
    using D = std::pair<int, int>;
    using Q = std::pair<D, int>;
    D inf{INT32_MAX, INT32_MAX};
    std::vector<D> dist(h * w, inf);
    std::vector<int> par(h * w, -1);
    std::priority_queue<Q, std::vector<Q>, std::greater<Q>> q;
    dist[id(start)] = {0, 0};
    q.emplace(dist[id(start)], id(start));
    while (!q.empty()) {
        auto [cost, k] = q.top();
        q.pop();
        if (cost != dist[k])
            continue;
        if (k == id(goal))
            break;
        Cell x{k / w, k % w};
        for (int d = 0; d < 4; ++d) {
            Cell y{x.r + detail::dr[d], x.c + detail::dc[d]};
            if (!ok(y))
                continue;
            D v{cost.first + (field[x.r][x.c] != "URDL"[d]), cost.second + 1};
            if (v < dist[id(y)]) {
                dist[id(y)] = v;
                par[id(y)] = d;
                q.emplace(v, id(y));
            }
        }
    }
    if (dist[id(goal)] == inf)
        return {};
    ArrowPlan out;
    for (Cell y = goal;;) {
        out.path.push_back(y);
        if (y == start)
            break;
        int d = par[id(y)];
        y.r -= detail::dr[d];
        y.c -= detail::dc[d];
        if (field[y.r][y.c] != "URDL"[d])
            out.changes.push_back({y, "URDL"[d]});
    }
    std::reverse(out.path.begin(), out.path.end());
    std::reverse(out.changes.begin(), out.changes.end());
    return out;
}
} // namespace eez::daily::board
