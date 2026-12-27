// https://28q.github.io/eezCPLibrary/daily/algorithm/NoMonochromeCornersPalette.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoMonochromeCornersPalette.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix no_monochrome_corners_palette(int h, int w) {
  if (h < 1 || w < 1 || h > 529 || w > 529) {
    throw std::invalid_argument("side 1..529");
  }
  int q = 23;
  for (int p : {2, 3, 5, 7, 11, 13, 17, 19, 23}) {
    if (p * p >= std::max(h, w)) {
      q = p;
      break;
    }
  }
  Matrix z(h, std::vector<std::int32_t>(w));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      z[i][j] = 1 + (i / q * (j / q) + i % q + j % q) % q;
    }
  }
  return z;
}
} // namespace eez::daily::board
