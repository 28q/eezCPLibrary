#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FashionModelUpgrades.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FashionModelUpgrades.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/BipartiteMatching.hpp"
namespace eez::daily::board {
struct FashionEdit {
    Cell cell;
    char model;
};
struct FashionPlan {
    int score;
    std::vector<FashionEdit> edits;
    Bits board;
};
inline std::optional<FashionPlan> fashion_model_upgrades(const Bits &g) {
    auto [n, w] = detail::shape(g);
    if (n != w)
        throw std::invalid_argument("square board required");
    if (!n)
        return FashionPlan{0, {}, g};
    std::vector<bool> row(n), col(n), rise(2 * n - 1), fall(2 * n - 1);
    Bits out = g;
    auto add = [](char &x, char piece) {
        if (x == '.')
            x = piece;
        else if (x != piece)
            x = 'o';
    };
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            char c = g[i][j];
            if (c != '.' && c != 'x' && c != '+' && c != 'o')
                throw std::invalid_argument("invalid model");
            if (c == 'x' || c == 'o') {
                if (row[i] || col[j])
                    return std::nullopt;
                row[i] = col[j] = true;
            }
            if (c == '+' || c == 'o') {
                if (rise[i + j] || fall[i - j + n - 1])
                    return std::nullopt;
                rise[i + j] = fall[i - j + n - 1] = true;
            }
        }
    int c = 0;
    std::vector<Cell> cells;
    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i < n; ++i) {
        if (!row[i]) {
            while (col[c])
                ++c;
            add(out[i][c++], 'x');
        }
        for (int j = 0; j < n; ++j)
            if (!rise[i + j] && !fall[i - j + n - 1]) {
                edges.emplace_back(i + j, i - j + n - 1);
                cells.push_back({i, j});
            }
    }
    auto matching = eez::daily::bipartite_matching(2 * n - 1, 2 * n - 1, edges);
    for (int id : matching.edge_ids) {
        auto [i, j] = cells[id];
        add(out[i][j], '+');
    }
    FashionPlan p{0, {}, out};
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            p.score += (out[i][j] == 'o' ? 2 : out[i][j] != '.');
            if (g[i][j] != out[i][j])
                p.edits.push_back({{i, j}, out[i][j]});
        }
    return p;
}
} // namespace eez::daily::board
