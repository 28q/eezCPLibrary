// https://28q.github.io/eezCPLibrary/daily/algorithm/TiltedBoxFill.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TiltedBoxFill.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct TiltedBoxVolume {
  long double left, spilled;
};
inline TiltedBoxVolume tilted_box_fill(long double l, long double w, long double h, long double deg,
                                       long double initial) {
  if (!std::isfinite(l) || !std::isfinite(w) || !std::isfinite(h) || !std::isfinite(deg) ||
      !std::isfinite(initial) || l <= 0 || h <= 0 || w <= 0 || deg < 0 || deg > 90 || initial < 0 ||
      initial > l * w * h) {
    throw std::invalid_argument("prism");
  }
  long double cap = l * w * h;
  if (deg == 90) {
    cap = 0;
  } else if (deg > 0) {
    long double t = std::tan(deg * std::acos(-1.L) / 180);
    cap = w * (l * t <= h ? l * (h - l * t / 2) : h * (h / t) / 2);
  }
  auto left = std::min(initial, cap);
  return {left, initial - left};
}
} // namespace eez::daily::board
