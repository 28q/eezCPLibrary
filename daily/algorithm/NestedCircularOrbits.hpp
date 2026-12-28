// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedCircularOrbits.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedCircularOrbits.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <complex>
#include <cmath>

namespace eez::daily::board {
struct CircularOrbit {
  int radius;
  std::int64_t period;
};
inline std::vector<std::complex<long double>>
nested_circular_orbits(const std::vector<CircularOrbit> &o, std::int64_t t) {
  std::complex<long double> p{};
  std::vector<std::complex<long double>> out;
  out.reserve(o.size());
  for (auto z : o) {
    if (z.radius < 0 || z.period <= 0) {
      throw std::invalid_argument("orbit");
    }
    auto a = 2 * std::acos(-1.L) * (static_cast<long double>(t % z.period) / z.period);
    p += std::polar(static_cast<long double>(z.radius), a);
    out.push_back(p);
  }
  return out;
}
} // namespace eez::daily::board
