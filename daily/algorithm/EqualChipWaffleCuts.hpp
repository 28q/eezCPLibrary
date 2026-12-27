#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualChipWaffleCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualChipWaffleCuts.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
struct WaffleCuts {
    std::vector<int> row_ends, col_ends;
};
inline std::optional<WaffleCuts> equal_chip_waffle_cuts(const Bits &g, int rows, int cols) {
    auto [h, w] = detail::bits(g);
    detail::positive(rows, cols);
    if (rows > h || cols > w)
        return std::nullopt;
    std::vector<int> a(h), b(w);
    int chips = 0;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (g[i][j] == '1') {
                ++a[i];
                ++b[j];
                ++chips;
            }
    if (chips % (rows * cols))
        return std::nullopt;
    auto split = [&](const std::vector<int> &v, int parts) {
        std::vector<int> ends;
        int target = chips / parts, sum = 0;
        for (int i = 0; i < int(v.size()); ++i) {
            sum += v[i];
            if (int(ends.size()) < parts - 1 && sum == target) {
                ends.push_back(i + 1);
                sum = 0;
            }
        }
        if (int(ends.size()) + 1 != parts || sum != target)
            return std::vector<int>{};
        ends.push_back(static_cast<int>(v.size()));
        return ends;
    };
    WaffleCuts z{split(a, rows), split(b, cols)};
    if (z.row_ends.empty() || z.col_ends.empty())
        return std::nullopt;
    int t = 0;
    for (int y : z.row_ends) {
        int l = 0;
        for (int x : z.col_ends) {
            int num = 0;
            for (int i = t; i < y; ++i)
                for (int j = l; j < x; ++j)
                    num += g[i][j] == '1';
            if (num != chips / (rows * cols))
                return std::nullopt;
            l = x;
        }
        t = y;
    }
    return z;
}
} // namespace eez::daily::board
