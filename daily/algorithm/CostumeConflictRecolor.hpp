#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CostumeConflictRecolor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CostumeConflictRecolor.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/BipartiteMatching.hpp"
namespace eez::daily::board {
struct CostumeEdit {
    Cell cell;
    std::int64_t new_value;
};
// Change minimum cells to fresh arbitrary integer labels so every row AND every column has distinct labels.
inline std::vector<CostumeEdit> costume_conflict_recolor(const Matrix &p) {
    auto [h, w] = detail::shape(p);
    std::map<std::int32_t, std::vector<Cell>> items;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            items[p[i][j]].push_back({i, j});
    std::vector<CostumeEdit> out;
    for (auto const &[value, list] : items) {
        (void)value;
        std::vector<int> row, col;
        for (auto c : list) {
            row.push_back(c.r);
            col.push_back(c.c);
        }
        auto unique = [](auto &v) {
            std::sort(v.begin(), v.end());
            v.erase(std::unique(v.begin(), v.end()), v.end());
        };
        unique(row);
        unique(col);
        std::vector<std::pair<int, int>> edge;
        for (auto c : list)
            edge.emplace_back(static_cast<int>(std::lower_bound(row.begin(), row.end(), c.r) - row.begin()),
                              static_cast<int>(std::lower_bound(col.begin(), col.end(), c.c) - col.begin()));
        auto m =
            eez::daily::bipartite_matching(static_cast<int>(row.size()), static_cast<int>(col.size()), edge);
        std::vector<bool> keep(list.size());
        for (int id : m.edge_ids)
            keep[id] = true;
        for (std::size_t i = 0; i < list.size(); ++i)
            if (!keep[i])
                out.push_back({list[i], std::int64_t(INT32_MAX) + 1 + static_cast<std::int64_t>(out.size())});
    }
    return out;
}
} // namespace eez::daily::board
