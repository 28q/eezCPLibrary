#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CascadeTriangleToggle.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CascadeTriangleToggle.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
inline std::vector<Cell> cascade_triangle_toggle(const Bits &from, const Bits &to) {
    auto s = detail::bits(from);
    if (detail::bits(to) != s)
        throw std::invalid_argument("unequal boards");
    int h = s.h, w = s.w;
    std::vector<char> l(w + 1), r(w + 1), a(w + 1), b(w + 1);
    std::vector<Cell> press;
    for (int i = 0; i < h; ++i) {
        std::fill(a.begin(), a.end(), 0);
        std::fill(b.begin(), b.end(), 0);
        for (int x = 0; x <= w; ++x) {
            a[std::max(0, x - 1)] ^= l[x];
            b[std::min(w, x + 1)] ^= r[x];
        }
        int active = 0;
        for (int j = 0; j < w; ++j) {
            active ^= l[j] ^ r[j];
            if ((from[i][j] != to[i][j]) != bool(active)) {
                press.push_back({i, j});
                a[std::max(0, j - 1)] ^= 1;
                b[std::min(w, j + 2)] ^= 1;
            }
        }
        l.swap(a);
        r.swap(b);
    }
    return press;
}
} // namespace eez::daily::board
