#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedAppleCutCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedAppleCutCount.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Cut off a nonempty top or left slice, keep the bottom-right piece. Each final slice needs >=1 apple.
inline std::uint32_t ordered_apple_cut_count(const Bits &p, int pieces, std::uint32_t mod) {
    if (pieces <= 0 || !mod)
        throw std::invalid_argument("positive count and modulus required");
    auto [h, w] = detail::bits(p);
    if (!h || !w)
        return 0;
    int n = h * w, ones = 0;
    std::vector<int> lo_r(n, h), lo_c(n, w);
    std::vector<std::uint32_t> d(n);
    for (int i = h - 1; i >= 0; --i)
        for (int j = w - 1; j >= 0; --j) {
            int k = i * w + j;
            if (p[i][j] == '1') {
                ++ones;
                lo_r[k] = i;
                lo_c[k] = j;
            }
            if (i + 1 < h) {
                lo_r[k] = std::min(lo_r[k], lo_r[k + w]);
                lo_c[k] = std::min(lo_c[k], lo_c[k + w]);
            }
            if (j + 1 < w) {
                lo_r[k] = std::min(lo_r[k], lo_r[k + 1]);
                lo_c[k] = std::min(lo_c[k], lo_c[k + 1]);
            }
            d[k] = (lo_r[k] < h) ? 1 % mod : 0;
        }
    if (pieces > ones || pieces > std::int64_t(h) + w - 1)
        return 0;
    auto add = [&](std::uint32_t a, std::uint32_t b) {
        return static_cast<std::uint32_t>((std::uint64_t(a) + b) % mod);
    };
    std::vector<std::uint32_t> down(n), right(n);
    for (int k = 2; k <= pieces; ++k) {
        for (int i = h - 1; i >= 0; --i)
            for (int j = w - 1; j >= 0; --j) {
                int x = i * w + j;
                down[x] = add(d[x], i + 1 < h ? down[x + w] : 0);
                right[x] = add(d[x], j + 1 < w ? right[x + 1] : 0);
            }
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j) {
                int x = i * w + j;
                d[x] = add(lo_r[x] < h - 1 ? down[(lo_r[x] + 1) * w + j] : 0,
                           lo_c[x] < w - 1 ? right[i * w + lo_c[x] + 1] : 0);
            }
    }
    return d[0];
}
} // namespace eez::daily::board
