// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangularHoleSurvival.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangularHoleSurvival.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>
namespace eez::daily::board {
inline long double rectangular_hole_survival(int h, int w, Cell l, Cell r) {
  if (h <= 0 || w <= 0 || h > 100000 || w > 100000 || l.r < 0 || l.c < 0 || l.r > r.r ||
      l.c > r.c || r.r >= h || r.c >= w) {
    throw std::invalid_argument("rectangle");
  }
  if ((l.r == 0 && l.c == 0) || (r.r == h - 1 && r.c == w - 1)) {
    return 0;
  }
  auto side = [](int x, int count) {
    long double s = 0, ln = std::log(2.L);
    for (int y = 0; y < count; ++y) {
      long double a = std::lgamma(1.L + x + y) - std::lgamma(1.L + x) - std::lgamma(1.L + y) -
                      (x + y + 1.L) * ln;
      s += std::exp(a);
    }
    return s;
  };
  return std::clamp((r.c + 1 < w ? side(r.c, l.r) : 0.L) + (r.r + 1 < h ? side(r.r, l.c) : 0.L),
                    0.L, 1.L);
}
} // namespace eez::daily::board
