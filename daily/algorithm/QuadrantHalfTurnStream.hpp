// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadrantHalfTurnStream.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadrantHalfTurnStream.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::string> quadrant_half_turn_stream(const std::vector<std::string> &a,
                                                          const std::vector<Cell> &cuts) {
  auto [h, w] = detail::shape(a);
  std::int64_t off_r = 0, off_c = 0;
  int sign = 1;
  auto mod = [](std::int64_t x, int m) {
    if (!m) {
      return std::int64_t(0);
    }
    x %= m;
    return x < 0 ? x + m : x;
  };
  for (auto p : cuts) {
    if (p.r < 0 || p.r > h || p.c < 0 || p.c > w) {
      throw std::invalid_argument("quadrant boundary");
    }
    sign = -sign;
    off_r = mod(std::int64_t(p.r) - 1 - off_r, h);
    off_c = mod(std::int64_t(p.c) - 1 - off_c, w);
  }
  auto b = a;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      b[mod(off_r + sign * r, h)][mod(off_c + sign * c, w)] = a[r][c];
    }
  }
  return b;
}
} // namespace eez::daily::board
