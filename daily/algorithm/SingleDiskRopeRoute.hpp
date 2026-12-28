// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleDiskRopeRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleDiskRopeRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <complex>
#include <cmath>

namespace eez::daily::board {
using RopePoint = std::complex<long double>;
struct DiskRope {
  long double length, arc;
};
inline DiskRope single_disk_rope_route(RopePoint a, RopePoint b, RopePoint o, long double r) {
  a -= o;
  b -= o;
  auto da = std::abs(a), db = std::abs(b), line = std::abs(b - a);
  if (!std::isfinite(r) || r < 0 || da < r || db < r) {
    throw std::invalid_argument("outside disk");
  }
  if (r == 0 || line == 0) {
    return {line, 0};
  }
  auto x = b - a;
  auto t = std::clamp(-std::real(a * std::conj(x)) / std::norm(x), 0.L, 1.L);
  if (std::abs(a + t * x) >= r) {
    return {line, 0};
  }
  auto ac = [](long double z) { return std::acos(std::clamp(z, -1.L, 1.L)); };
  auto phi = ac(std::real(a * std::conj(b)) / (da * db)),
       arc = r * std::max(0.L, phi - ac(r / da) - ac(r / db));
  return {std::sqrt((da - r) * (da + r)) + std::sqrt((db - r) * (db + r)) + arc, arc};
}
} // namespace eez::daily::board
