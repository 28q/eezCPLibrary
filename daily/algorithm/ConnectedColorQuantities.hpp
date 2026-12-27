// https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedColorQuantities.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedColorQuantities.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix connected_color_quantities(int h, int w, const std::vector<int> &counts) {
  if (h < 0 || w < 0 || std::int64_t(h) * w >= std::numeric_limits<int>::max()) {
    throw std::invalid_argument("dimensions");
  }
  int S = h * w, used = 0;
  for (int x : counts) {
    if (x <= 0 || x > S - used) {
      throw std::invalid_argument("color counts");
    }
    used += x;
  }
  if (used != S) {
    throw std::invalid_argument("total");
  }
  Matrix a(h, std::vector<std::int32_t>(w));
  int i = 0, color = 0;
  for (int cnt : counts) {
    ++color;
    while (cnt--) {
      int r = i / w, c = i % w;
      a[r][r % 2 ? w - 1 - c : c] = color;
      ++i;
    }
  }
  return a;
}
} // namespace eez::daily::board
