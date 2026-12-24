#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WallBlockedBishopPlacement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WallBlockedBishopPlacement.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/BipartiteMatching.hpp"
namespace eez::daily::board {
// Place as many bishops as possible. A forbidden (#) cell stops a diagonal ray.
inline std::vector<Cell> wall_blocked_bishop_placement(const Bits &field) {
    auto [h, w] = detail::shape(field);
    std::vector<int> a(h * w, -1), b(h * w, -1);
    int na = 0, nb = 0;
    std::vector<Cell> cell;
    std::vector<std::pair<int, int>> e;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            if (field[i][j] == '#')
                continue;
            if (field[i][j] != '.')
                throw std::invalid_argument("bishop board syntax");
            int k = i * w + j;
            a[k] = i && j && a[k - w - 1] >= 0 ? a[k - w - 1] : na++;
            b[k] = i && j + 1 < w && b[k - w + 1] >= 0 ? b[k - w + 1] : nb++;
            e.emplace_back(a[k], b[k]);
            cell.push_back({i, j});
        }
    auto m = eez::daily::bipartite_matching(na, nb, e);
    std::vector<Cell> out;
    for (int x : m.edge_ids)
        out.push_back(cell[x]);
    return out;
}
} // namespace eez::daily::board
