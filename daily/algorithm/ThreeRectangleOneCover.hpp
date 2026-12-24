#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRectangleOneCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRectangleOneCover.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
struct CoverBox {
    int t, b, l, r;
};
struct ThreeBoxCover {
    int area;
    std::array<CoverBox, 3> boxes;
};
inline std::optional<ThreeBoxCover> three_rectangle_one_cover(const Bits &g) {
    auto [h, w] = detail::bits(g);
    if (!h || !w)
        return std::nullopt;
    std::vector<std::vector<int>> p(h + 1, std::vector<int>(w + 1));
    for (int i = 0; i < h; ++i) {
        int sum = 0;
        for (int j = 0; j < w; ++j) {
            sum += g[i][j] == '1';
            p[i + 1][j + 1] = p[i][j + 1] + sum;
        }
    }
    auto count = [&](int t, int b, int l, int r) { return (p[b][r] - p[t][r]) - (p[b][l] - p[t][l]); };
    if (p[h][w] < 3)
        return std::nullopt;
    auto first = [](int lo, int hi, auto pred) {
        while (lo < hi) {
            int m = lo + (hi - lo) / 2;
            if (pred(m))
                hi = m;
            else
                lo = m + 1;
        }
        return lo;
    };
    auto trim = [&](CoverBox x) {
        auto [t, b, l, r] = x;
        return CoverBox{first(t, b - 1, [&](int i) { return count(t, i + 1, l, r) > 0; }),
                        first(t + 1, b, [&](int i) { return count(i, b, l, r) == 0; }),
                        first(l, r - 1, [&](int j) { return count(t, b, l, j + 1) > 0; }),
                        first(l + 1, r, [&](int j) { return count(t, b, j, r) == 0; })};
    };
    std::optional<ThreeBoxCover> ans;
    auto offer = [&](CoverBox a, CoverBox b, CoverBox c) {
        std::array<CoverBox, 3> boxes{a, b, c};
        int cost = 0;
        for (auto &x : boxes) {
            if (!count(x.t, x.b, x.l, x.r))
                return;
            x = trim(x);
            cost += (x.b - x.t) * (x.r - x.l);
        }
        if (!ans || cost < ans->area)
            ans = ThreeBoxCover{cost, boxes};
    };
    for (int i = 1; i < h; ++i) {
        for (int k = i + 1; k < h; ++k)
            offer({0, i, 0, w}, {i, k, 0, w}, {k, h, 0, w});
        for (int j = 1; j < w; ++j) {
            offer({0, i, 0, w}, {i, h, 0, j}, {i, h, j, w});
            offer({i, h, 0, w}, {0, i, 0, j}, {0, i, j, w});
            offer({0, h, 0, j}, {0, i, j, w}, {i, h, j, w});
            offer({0, h, j, w}, {0, i, 0, j}, {i, h, 0, j});
        }
    }
    for (int j = 1; j < w; ++j)
        for (int k = j + 1; k < w; ++k)
            offer({0, h, 0, j}, {0, h, j, k}, {0, h, k, w});
    return ans;
}
} // namespace eez::daily::board
