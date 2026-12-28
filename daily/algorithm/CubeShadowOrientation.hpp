// https://28q.github.io/eezCPLibrary/daily/algorithm/CubeShadowOrientation.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CubeShadowOrientation.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <cmath>

namespace eez::daily::board {
inline std::array<std::array<long double, 3>, 3> cube_shadow_orientation(long double area) {
  auto rt2 = std::sqrt(2.L), rt3 = std::sqrt(3.L);
  if (!std::isfinite(area) || area < 1 || area > rt3) {
    throw std::invalid_argument("shadow area");
  }
  long double z = std::acos(-1.L) / 4, x = 0, lo = 0, hi = area <= rt2 ? z : std::atan(1 / rt2);
  for (int i = 0; i < 80; ++i) {
    auto t = (lo + hi) / 2;
    auto s = area <= rt2 ? std::cos(t) + std::sin(t) : rt2 * std::cos(t) + std::sin(t);
    if (s < area) {
      lo = t;
    } else {
      hi = t;
    }
  }
  if (area <= rt2) {
    z = (lo + hi) / 2;
  } else {
    x = (lo + hi) / 2;
  }
  auto cz = std::cos(z) / 2, sz = std::sin(z) / 2, cx = std::cos(x), sx = std::sin(x);
  return {{{cz, sz * cx, sz * sx}, {-sz, cz * cx, cz * sx}, {0, -sx / 2, cx / 2}}};
}
} // namespace eez::daily::board
