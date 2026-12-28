// https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularFieldCenters.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularFieldCenters.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>
namespace eez::daily::board {
struct TriangleFieldCenter {
  long double x, y;
};
inline TriangleFieldCenter triangular_field_center(std::uint32_t id) {
  std::uint64_t lo = 0, hi = 65536;
  while (lo + 1 < hi) {
    auto m = (lo + hi) / 2;
    if (m * m <= id) {
      lo = m;
    } else {
      hi = m;
    }
  }
  auto r = static_cast<std::int64_t>(lo), c = std::int64_t(id - lo * lo);
  return {(c - r) / 2.L, (r + (c % 2 ? 1.L / 3 : 2.L / 3)) * std::sqrt(3.L) / 2};
}
inline long double triangular_field_distance(std::uint32_t i, std::uint32_t j) {
  auto a = triangular_field_center(i), b = triangular_field_center(j);
  return std::hypot(a.x - b.x, a.y - b.y);
}
} // namespace eez::daily::board
