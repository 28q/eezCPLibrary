#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDistanceLatticeSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDistanceLatticeSelection.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> two_distance_lattice_selection(int n, std::uint64_t d1, std::uint64_t d2) {
    if (n <= 0 || d1 == 0 || d2 == 0)
        throw std::invalid_argument("positive arguments required");
    if (n > 23170)
        throw std::length_error("selection grid too large");
    auto form = [](std::uint64_t d) {
        int s = 0;
        while (d % 4 == 0) {
            d /= 4;
            ++s;
        }
        return std::pair{s, d % 2 != 0};
    };
    auto [s, a] = form(d1);
    auto [t, b] = form(d2);
    auto color = [](int x, int y, int k, bool both) { return ((x >> k) ^ (both ? (y >> k) : 0)) & 1; };
    auto label = [&](int x, int y) { return 2 * color(x, y, s, a) + color(x, y, t, b); };
    int cnt[4] = {};
    for (int i = 0; i < 2 * n; ++i)
        for (int j = 0; j < 2 * n; ++j)
            ++cnt[label(i, j)];
    int k = 0;
    while (cnt[k] < n * n)
        ++k;
    std::vector<Cell> out;
    out.reserve(n * n);
    for (int i = 0; i < 2 * n && int(out.size()) < n * n; ++i)
        for (int j = 0; j < 2 * n && int(out.size()) < n * n; ++j)
            if (label(i, j) == k)
                out.push_back({i, j});
    return out;
}
} // namespace eez::daily::board
