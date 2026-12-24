#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaDominoRectangle.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaDominoRectangle.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Tile an empty H-by-W rectangle with exactly horizontal domino count k.
inline std::optional<std::vector<std::pair<Cell, Cell>>> quota_domino_rectangle(int h, int w,
                                                                                std::int64_t k) {
    if (h < 0 || w < 0 || std::int64_t(h) * w > INT32_MAX - 1)
        throw std::length_error("domino board dimensions");
    int area = h * w;
    if (k < 0 || k > area / 2 || area % 2)
        return {};
    std::vector<std::pair<Cell, Cell>> out;
    if (!area)
        return out;
    int top = h & 1, left = w & 1;
    if (top)
        k -= w / 2;
    auto rem = std::int64_t(h - top) * (w - left) / 2;
    if (k < 0 || k > rem || k % 2)
        return {};
    if (top)
        for (int j = 0; j < w; j += 2)
            out.emplace_back(Cell{0, j}, Cell{0, j + 1});
    if (left)
        for (int i = 0; i < h; i += 2)
            out.emplace_back(Cell{i, 0}, Cell{i + 1, 0});
    for (int i = top; i < h; i += 2)
        for (int j = left; j < w; j += 2)
            if (k) {
                out.emplace_back(Cell{i, j}, Cell{i, j + 1});
                out.emplace_back(Cell{i + 1, j}, Cell{i + 1, j + 1});
                k -= 2;
            } else {
                out.emplace_back(Cell{i, j}, Cell{i + 1, j});
                out.emplace_back(Cell{i, j + 1}, Cell{i + 1, j + 1});
            }
    return out;
}
} // namespace eez::daily::board
