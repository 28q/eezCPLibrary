// https://28q.github.io/eezCPLibrary/daily/algorithm/EquispacedPolylineStops.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EquispacedPolylineStops.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <complex>
#include <cmath>

namespace eez::daily::board {
using PolylineStop = std::complex<long double>;
inline std::vector<PolylineStop> equispaced_polyline_stops(const std::vector<PolylineStop> &p,
                                                           int k) {
  if (p.empty() || k < 2) {
    throw std::invalid_argument("path/count");
  }
  std::vector<PolylineStop> a;
  std::vector<long double> s;
  for (auto z : p) {
    if (!std::isfinite(z.real()) || !std::isfinite(z.imag())) {
      throw std::invalid_argument("finite coordinate");
    }
    if (a.empty() || a.back() != z) {
      s.push_back(a.empty() ? 0 : s.back() + std::abs(z - a.back()));
      a.push_back(z);
    }
  }
  std::vector<PolylineStop> out(k, a.front());
  if (a.size() == 1) {
    return out;
  }
  std::size_t j = 1;
  for (int i = 1; i < k - 1; ++i) {
    long double x = s.back() * (static_cast<long double>(i) / (k - 1));
    while (j + 1 < a.size() && s[j] < x) {
      ++j;
    }
    out[i] = a[j - 1] + (a[j] - a[j - 1]) * ((x - s[j - 1]) / (s[j] - s[j - 1]));
  }
  out.back() = a.back();
  return out;
}
} // namespace eez::daily::board
