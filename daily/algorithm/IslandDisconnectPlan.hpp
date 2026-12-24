#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IslandDisconnectPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IslandDisconnectPlan.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/Lowlink.hpp"
namespace eez::daily::board {
// Delete fewest land cells to make the number of four-connected islands different from one.
inline std::vector<Cell> island_disconnect_plan(const Bits &p) {
    auto [h, w] = detail::bits(p);
    std::vector<int> id(h * w, -1);
    std::vector<Cell> cell;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (p[i][j] == '1') {
                id[i * w + j] = static_cast<int>(cell.size());
                cell.push_back({i, j});
            }
    if (cell.empty())
        return {};
    std::vector<std::pair<int, int>> edges;
    std::vector<std::vector<int>> nb(cell.size());
    for (int i = 0; i < static_cast<int>(cell.size()); ++i) {
        auto x = cell[i];
        for (int d : {1, 2}) {
            int r = x.r + detail::dr[d], c = x.c + detail::dc[d];
            if (r >= h || c >= w || id[r * w + c] < 0)
                continue;
            int j = id[r * w + c];
            edges.emplace_back(i, j);
            nb[i].push_back(j);
            nb[j].push_back(i);
        }
    }
    std::vector<int> q{0};
    std::vector<bool> seen(cell.size());
    seen[0] = true;
    for (std::size_t i = 0; i < q.size(); ++i)
        for (int y : nb[q[i]])
            if (!seen[y]) {
                seen[y] = true;
                q.push_back(y);
            }
    if (q.size() != cell.size())
        return {};
    if (cell.size() <= 2)
        return cell;
    eez::daily::Lowlink low(static_cast<int>(cell.size()), edges);
    for (int i = 0; i < static_cast<int>(cell.size()); ++i)
        if (low.articulation[i])
            return {cell[i]};
    std::vector<Cell> out;
    for (int x : nb[0])
        out.push_back(cell[x]);
    return out;
}
} // namespace eez::daily::board
