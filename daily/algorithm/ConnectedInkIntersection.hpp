#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedInkIntersection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedInkIntersection.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<Bits, Bits> connected_ink_intersection(const Bits &ink) {
    auto [h, w] = detail::bits(ink);
    if (h < 3 || w < 3)
        throw std::invalid_argument("need interior");
    Bits a = ink, b = ink;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            if ((i == 0 || j == 0 || i == h - 1 || j == w - 1) && ink[i][j] == '1')
                throw std::invalid_argument("border must be blank");
            bool spine = j == 0 || (j != w - 1 && i % 2 == 0);
            (spine ? a : b)[i][j] = '1';
        }
    return {a, b};
}
} // namespace eez::daily::board
