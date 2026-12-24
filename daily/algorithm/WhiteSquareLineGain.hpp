#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteSquareLineGain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteSquareLineGain.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct WhiteSquarePlan {
    int white_lines;
    Cell top_left;
};
// Repaint one k x k square to 0; maximize number of entirely zero rows plus zero columns.
inline std::optional<WhiteSquarePlan> white_square_line_gain(const Bits &p, int k) {
    if (k <= 0)
        throw std::invalid_argument("nonpositive square");
    auto [h, w] = detail::bits(p);
    if (k > h || k > w)
        return {};
    int H = h - k + 1, W = w - k + 1, base = 0;
    std::vector<std::int64_t> d(H * W);
    auto add = [&](int t, int l, int b, int r) {
        t = std::max(t, 0);
        l = std::max(l, 0);
        b = std::min(b, H - 1);
        r = std::min(r, W - 1);
        if (t > b || l > r)
            return;
        ++d[t * W + l];
        if (b + 1 < H)
            --d[(b + 1) * W + l];
        if (r + 1 < W)
            --d[t * W + (r + 1)];
        if (b + 1 < H && r + 1 < W)
            ++d[(b + 1) * W + (r + 1)];
    };
    for (int i = 0; i < h; ++i) {
        int l = w, r = -1;
        for (int j = 0; j < w; ++j)
            if (p[i][j] == '1') {
                l = std::min(l, j);
                r = j;
            }
        if (r < 0)
            ++base;
        else
            add(i - k + 1, r - k + 1, i, l);
    }
    for (int j = 0; j < w; ++j) {
        int t = h, b = -1;
        for (int i = 0; i < h; ++i)
            if (p[i][j] == '1') {
                t = std::min(t, i);
                b = i;
            }
        if (b < 0)
            ++base;
        else
            add(b - k + 1, j - k + 1, t, j);
    }
    WhiteSquarePlan out{-1, {0, 0}};
    for (int i = 0; i < H; ++i) {
        std::int64_t acc = 0;
        for (int j = 0; j < W; ++j) {
            int x = i * W + j;
            acc += d[x];
            d[x] = acc + (i ? d[x - W] : 0);
            auto v = base + d[x];
            if (v > out.white_lines)
                out = {static_cast<int>(v), {i, j}};
        }
    }
    return out;
}
} // namespace eez::daily::board
