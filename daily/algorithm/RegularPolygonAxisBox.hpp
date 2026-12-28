// https://28q.github.io/eezCPLibrary/daily/algorithm/RegularPolygonAxisBox.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RegularPolygonAxisBox.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct RegularBoxPoint {
  long double x, y;
};
struct RegularAxisBox {
  long double xmin, xmax, ymin, ymax;
  long double area() const { return (xmax - xmin) * (ymax - ymin); }
};
inline RegularAxisBox regular_polygon_axis_box(int n, RegularBoxPoint a, RegularBoxPoint b,
                                               RegularBoxPoint c) {
  if (n < 3) {
    throw std::invalid_argument("polygon size");
  }
  long double u = b.x - a.x, v = b.y - a.y, s = c.x - a.x, t = c.y - a.y, det = 2 * (u * t - v * s);
  if (det == 0) {
    throw std::invalid_argument("noncollinear vertices");
  }
  long double f = u * u + v * v, g = s * s + t * t, ox = (f * t - v * g) / det,
              oy = (u * g - f * s) / det;
  RegularAxisBox z{a.x, a.x, a.y, a.y};
  for (int i = 1; i < n; ++i) {
    auto theta = 2 * std::acos(-1.L) * i / n, si = std::sin(theta), co = std::cos(theta),
         x = a.x + ox - ox * co + oy * si, y = a.y + oy - ox * si - oy * co;
    z.xmin = std::min(z.xmin, x);
    z.xmax = std::max(z.xmax, x);
    z.ymin = std::min(z.ymin, y);
    z.ymax = std::max(z.ymax, y);
  }
  return z;
}
} // namespace eez::daily::board
