// https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredShapeOverprint.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredShapeOverprint.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
struct ColorInkShape {
  bool circle;
  int x, y, size;
  std::array<int, 3> rgb;
};
inline std::array<int, 3> colored_shape_overprint(const std::vector<ColorInkShape> &a, int x,
                                                  int y) {
  using I = std::int64_t;
  auto valid = [](int p) { return std::abs(I(p)) <= 100000000; };
  if (!valid(x) || !valid(y)) {
    throw std::out_of_range("query");
  }
  std::array<I, 3> sum{};
  I n = 0;
  bool border = false;
  for (auto z : a) {
    if (!valid(z.x) || !valid(z.y) || z.size < 0 || z.size > 100000000) {
      throw std::out_of_range("shape");
    }
    for (int c : z.rgb) {
      if (c < 0 || c > 255) {
        throw std::out_of_range("RGB");
      }
    }
    I u = I(x) - z.x, v = I(y) - z.y;
    bool inside = false;
    if (z.circle) {
      I s = u * u + v * v, d = I(z.size) * z.size;
      border |= s == d;
      inside = s < d;
    } else if (u >= 0 && v >= 0 && u <= z.size && v <= z.size) {
      bool edge = u == 0 || v == 0 || u == z.size || v == z.size;
      border |= edge;
      inside = !edge;
    }
    if (inside) {
      ++n;
      for (int k = 0; k < 3; ++k) {
        sum[k] += z.rgb[k];
      }
    }
  }
  if (border) {
    return {0, 0, 0};
  }
  if (!n) {
    return {255, 255, 255};
  }
  std::array<int, 3> v{};
  for (int k = 0; k < 3; ++k) {
    v[k] = int((sum[k] + n / 2) / n);
  }
  return v;
}
} // namespace eez::daily::board
