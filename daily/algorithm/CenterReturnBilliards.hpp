// https://28q.github.io/eezCPLibrary/daily/algorithm/CenterReturnBilliards.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CenterReturnBilliards.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct CenterReturnShot {
  long double degrees, speed, vx, vy;
};
inline CenterReturnShot center_return_billiards(int w, int h, long double seconds, int vertical,
                                                int horizontal) {
  if (w <= 0 || h <= 0 || !std::isfinite(seconds) || seconds <= 0 || vertical < 0 ||
      horizontal < 0) {
    throw std::invalid_argument("table/time/count");
  }
  long double x = static_cast<long double>(w) * vertical / seconds,
              y = static_cast<long double>(h) * horizontal / seconds;
  return {std::atan2(y, x) * 180 / std::acos(-1.L), std::hypot(x, y), x, y};
}
} // namespace eez::daily::board
