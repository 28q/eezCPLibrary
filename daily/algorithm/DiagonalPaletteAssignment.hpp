#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalPaletteAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalPaletteAssignment.hpp.html
#include "detail/grid_operation_base.inc"
#include "../optimization/RectangularAssignment.hpp"
namespace eez::daily::board {
struct DiagonalPalettePlan {
    std::int64_t cost;
    std::vector<int> palette;
};
// Color class (r+c) mod k uniformly; all k class colors distinct. Nonnegative recolor cost table.
inline std::optional<DiagonalPalettePlan> diagonal_palette_assignment(const Matrix &p, int k,
                                                                      const Matrix &price) {
    if (k <= 0)
        throw std::invalid_argument("positive class count required");
    auto [h, w] = detail::shape(p);
    auto [c, d] = detail::shape(price);
    if (c != d)
        throw std::invalid_argument("price table not square");
    for (auto const &row : price)
        for (auto x : row)
            if (x < 0)
                throw std::invalid_argument("negative paint cost");
    for (auto const &row : p)
        for (auto x : row)
            if (x < 0 || x >= c)
                throw std::invalid_argument("input color out of palette");
    if (k > c)
        return {};
    std::vector<std::vector<std::int64_t>> cost(k, std::vector<std::int64_t>(c));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            int s = static_cast<int>((std::int64_t(i) + j) % k);
            for (int x = 0; x < c; ++x)
                cost[s][x] += price[p[i][j]][x];
        }
    std::int64_t base = 0;
    for (auto &row : cost) {
        auto least = *std::min_element(row.begin(), row.end());
        base += least;
        for (auto &x : row)
            x -= least;
    }
    auto r = eez::daily::rectangular_assignment(cost);
    DiagonalPalettePlan plan{base + r.cost, {}};
    for (auto x : r.column)
        plan.palette.push_back(static_cast<int>(x));
    return plan;
}
} // namespace eez::daily::board
