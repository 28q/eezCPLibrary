// https://28q.github.io/eezCPLibrary/daily/algorithm/MorleyTrisectorTriangle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MorleyTrisectorTriangle.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <complex>
#include <array>
#include <cmath>

namespace eez::daily::board {
using MorleyPoint = std::complex<long double>;
inline std::array<MorleyPoint, 3> morley_trisector_triangle(MorleyPoint a, MorleyPoint b,
                                                            MorleyPoint c) {
  auto cross = [](MorleyPoint u, MorleyPoint v) { return std::imag(std::conj(u) * v); };
  if (cross(b - a, c - a) == 0) {
    throw std::invalid_argument("degenerate triangle");
  }
  auto point = [&](MorleyPoint p, MorleyPoint q, MorleyPoint r) {
    auto u = q - p, v = p - q;
    u *= std::polar(1.L, std::arg((r - p) / u) / 3);
    v *= std::polar(1.L, std::arg((r - q) / v) / 3);
    return p + u * (cross(q - p, v) / cross(u, v));
  };
  return {point(b, c, a), point(c, a, b), point(a, b, c)};
}
} // namespace eez::daily::board
