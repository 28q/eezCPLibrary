// https://28q.github.io/eezCPLibrary/daily/algorithm/FourColorGridDerangement.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourColorGridDerangement.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Bits four_color_grid_derangement(const Bits &g) {
  auto [h, w] = detail::shape(g);
  Bits a = g;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (g[r][c] < 'A' || g[r][c] > 'D') {
        throw std::invalid_argument("palette");
      }
      for (char v = 'A'; v <= 'D'; ++v) {
        if (v != g[r][c] && (!r || v != a[r - 1][c]) && (!c || v != a[r][c - 1])) {
          a[r][c] = v;
          break;
        }
      }
    }
  }
  return a;
}
} // namespace eez::daily::board
