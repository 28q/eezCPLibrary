// https://28q.github.io/eezCPLibrary/daily/algorithm/TangentCircleRingGaps.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TangentCircleRingGaps.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct CircleRingGaps {
  long double radius, center_area, rim_area;
};
inline CircleRingGaps tangent_circle_ring_gaps(long double R, int n) {
  if (!std::isfinite(R) || R < 0 || n < 1) {
    throw std::invalid_argument("radius/count");
  }
  const long double pi = std::acos(-1.L);
  if (n == 1) {
    return {R, 0, 0};
  }
  if (n == 2) {
    return {R / 2, 0, pi * R * R / 2};
  }
  auto t = pi / n, s = std::sin(t), r = R * s / (1 + s), d = R - r;
  auto inner = n * (d * d * std::sin(2 * t) / 2 - r * r * (pi / 2 - t));
  return {r, inner, pi * (R * R - n * r * r) - inner};
}
} // namespace eez::daily::board
