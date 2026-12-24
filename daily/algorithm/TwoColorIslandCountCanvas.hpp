#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorIslandCountCanvas.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorIslandCountCanvas.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Bits two_color_island_count_canvas(int zeros, int ones, int width = 100) {
    if (zeros < 1 || ones < 1 || width < 3 || width > std::numeric_limits<int>::max() - 1)
        throw std::invalid_argument("invalid counts or width");
    int slots = (width - 1) / 2;
    auto bands = [&](int n) { return (std::int64_t(n) - 1 + slots - 1) / slots; };
    auto a = bands(ones), b = bands(zeros), h = 2 * (a + b) + 2;
    if (h > (std::numeric_limits<int>::max() - 1) / width)
        throw std::length_error("canvas too large");
    Bits g(h, std::string(width, '0'));
    for (int i = 2 * a + 1; i < h; ++i)
        g[i].assign(width, '1');
    for (int k = 0; k < ones - 1; ++k)
        g[2 * (k / slots)][1 + 2 * (k % slots)] = '1';
    for (int k = 0; k < zeros - 1; ++k)
        g[2 * a + 2 + 2 * (k / slots)][1 + 2 * (k % slots)] = '0';
    return g;
}
} // namespace eez::daily::board
