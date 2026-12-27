// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadrantKnightDistance.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadrantKnightDistance.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t quadrant_knight_distance(std::int64_t x, std::int64_t y) {
  constexpr std::int64_t lim = 1000000000000000000LL;
  if (x < 0 || y < 0 || x > lim || y > lim) {
    throw std::invalid_argument("coordinate");
  }
  if (x < y) {
    std::swap(x, y);
  }
  if (x == 1 && !y) {
    return 3;
  }
  if ((x == 1 && y == 1) || (x == 2 && y == 2)) {
    return 4;
  }
  auto d = std::max((x + 1) / 2, (x + y + 2) / 3);
  return d + ((d ^ x ^ y) & 1);
}
} // namespace eez::daily::board
