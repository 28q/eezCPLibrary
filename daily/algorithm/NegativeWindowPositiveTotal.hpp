#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NegativeWindowPositiveTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NegativeWindowPositiveTotal.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<std::vector<std::int64_t>>> negative_window_positive_total(int h, int w,
                                                                                            int a, int b) {
    detail::positive(h, w);
    detail::positive(a, b);
    if (a > h || b > w)
        throw std::invalid_argument("window outside board");
    if (h % a == 0 && w % b == 0)
        return std::nullopt;
    if (1LL * h * w > std::numeric_limits<int>::max() - 1)
        throw std::length_error("board index limit");
    bool rows = h % a != 0;
    int n = rows ? h : w, p = rows ? a : b;
    std::int64_t x = n / p + 1;
    std::vector<std::vector<std::int64_t>> g(h, std::vector<std::int64_t>(w));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            g[i][j] = ((rows ? i : j) % p == p - 1) ? -(p - 1) * x - 1 : x;
    return g;
}
} // namespace eez::daily::board
