// https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalRectangleSuccessor.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalRectangleSuccessor.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<int, int> diagonal_rectangle_successor(int h, int w) {
  using I = std::int64_t;
  if (h <= 0 || h >= w || w > 1000000) {
    throw std::invalid_argument("wide integer rectangle");
  }
  auto key = [](int x, int y) { return std::pair<I, int>{I(x) * x + I(y) * y, x}; };
  auto target = key(h, w), best = key(h, w + 1);
  std::pair<int, int> out{h, w + 1};
  for (int x = 1; key(x, x + 1) <= best; ++x) {
    int lo = x + 1, hi = 2 * w + 2;
    while (lo < hi) {
      int m = lo + (hi - lo) / 2;
      if (key(x, m) > target) {
        hi = m;
      } else {
        lo = m + 1;
      }
    }
    auto k = key(x, lo);
    if (k < best) {
      best = k;
      out = {x, lo};
    }
  }
  return out;
}
} // namespace eez::daily::board
