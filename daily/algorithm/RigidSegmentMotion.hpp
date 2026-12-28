// https://28q.github.io/eezCPLibrary/daily/algorithm/RigidSegmentMotion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RigidSegmentMotion.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <complex>
#include <cmath>

namespace eez::daily::board {
using MotionPoint = std::complex<long double>;
enum class SegmentMotionKind { stationary, translate, rotate };
struct RigidSegmentTransform {
  SegmentMotionKind kind;
  MotionPoint parameter;
  long double degrees;
};
inline RigidSegmentTransform rigid_segment_motion(MotionPoint a, MotionPoint b, MotionPoint A,
                                                  MotionPoint B, long double eps = 1e-7L) {
  auto u = b - a, v = B - A;
  if (!(eps >= 0) || std::abs(u) <= eps || std::abs(v) <= eps ||
      std::abs(std::abs(u) - std::abs(v)) > eps * std::max(1.L, std::abs(u))) {
    throw std::invalid_argument("same nonzero length");
  }
  if (std::abs(u - v) <= eps) {
    if (std::abs(A - a) <= eps) {
      return {SegmentMotionKind::stationary, {0, 0}, 0};
    }
    return {SegmentMotionKind::translate, A - a, 0};
  }
  auto rot = v / u;
  rot /= std::abs(rot);
  auto center = (A - rot * a) / (MotionPoint{1, 0} - rot);
  long double deg = std::arg(rot) * 180 / std::acos(-1.L);
  if (deg < 0) {
    deg += 360;
  }
  return {SegmentMotionKind::rotate, center, deg};
}
} // namespace eez::daily::board
