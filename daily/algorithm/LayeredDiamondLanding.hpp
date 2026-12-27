// https://28q.github.io/eezCPLibrary/daily/algorithm/LayeredDiamondLanding.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LayeredDiamondLanding.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>
namespace eez::daily::board {
inline long double layered_diamond_landing(int n, int x, int y) {
  if (n < 0 || n > 1000000 || x < -10000 || x > 10000 || y < -10000 || y > 10000) {
    throw std::invalid_argument("diamond range");
  }
  if (y < 0 || ((std::abs(x) + y) & 1)) {
    return 0;
  }
  int l = (std::abs(x) + y) / 2, used = l * (2 * l - 1), cap = 2 * l, t = n - used;
  if (t <= 0) {
    return 0;
  }
  if (t >= 4 * l + 1) {
    return 1;
  }
  if (x == 0 || y + 1 > t || y + 1 > cap) {
    return 0;
  }
  if (y + 1 <= t - cap) {
    return 1;
  }
  long double ans = 0, logbase = std::lgamma(t + 1.L) - t * std::log(2.L);
  for (int k = y + 1; k <= t; ++k) {
    ans += std::exp(logbase - std::lgamma(k + 1.L) - std::lgamma(t - k + 1.L));
  }
  return std::clamp(ans, 0.L, 1.L);
}
} // namespace eez::daily::board
