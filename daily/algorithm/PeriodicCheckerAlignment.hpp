#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicCheckerAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicCheckerAlignment.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
struct CheckerWish {
    std::int64_t row, col;
    bool black;
};
struct CheckerAlignment {
    int row, col;
    std::int64_t matched;
};
inline CheckerAlignment periodic_checker_alignment(int k, const std::vector<CheckerWish> &p) {
    if (k <= 0)
        throw std::invalid_argument("positive tile size");
    if (k > 11584 || p.size() > std::numeric_limits<int>::max())
        throw std::length_error("grid limit");
    int d = 2 * k;
    auto rem = [&](std::int64_t x) {
        int y = static_cast<int>(x % d);
        return y < 0 ? y + d : y;
    };
    std::vector<std::vector<std::int64_t>> a(d + 1, std::vector<std::int64_t>(d + 1));
    for (auto x : p)
        ++a[1 + (rem(x.row) + (x.black ? 0 : k)) % d][1 + rem(x.col)];
    for (int i = 1; i <= d; ++i) {
        std::int64_t sum = 0;
        for (int j = 1; j <= d; ++j) {
            sum += a[i][j];
            a[i][j] = sum + a[i - 1][j];
        }
    }
    auto rect = [&](int x, int y, int u, int v) { return (a[u][v] - a[x][v]) - (a[u][y] - a[x][y]); };
    auto square = [&](int i, int j) {
        auto u = std::min(i + k, d), v = std::min(j + k, d);
        return rect(i, j, u, v) + rect(0, j, i + k - u, v) + rect(i, 0, u, j + k - v) +
               rect(0, 0, i + k - u, j + k - v);
    };
    CheckerAlignment out{0, 0, -1};
    for (int i = 0; i < d; ++i)
        for (int j = 0; j < k; ++j) {
            auto s = square(i, j) + square((i + k) % d, j + k);
            if (s > out.matched)
                out = {i, j, s};
        }
    return out;
}
} // namespace eez::daily::board
