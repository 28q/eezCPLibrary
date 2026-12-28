// https://28q.github.io/eezCPLibrary/daily/algorithm/TetheredBalloonCeiling.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TetheredBalloonCeiling.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct BalloonAnchor {
  int x, y, length;
};
struct BalloonCeiling {
  long double x, y, height;
};
inline std::optional<BalloonCeiling> tethered_balloon_ceiling(const std::vector<BalloonAnchor> &a) {
  using F = long double;
  if (a.empty()) {
    throw std::invalid_argument("no tethers");
  }
  for (auto c : a) {
    if (std::abs(std::int64_t(c.x)) > 1000000 || std::abs(std::int64_t(c.y)) > 1000000 ||
        c.length < 0 || c.length > 1000000) {
      throw std::out_of_range("tether");
    }
  }
  F best = -std::numeric_limits<F>::infinity(), bx = 0, by = 0;
  auto sq = [](F t) { return t * t; };
  auto check = [&](F x, F y) {
    F z = std::numeric_limits<F>::infinity();
    for (auto c : a) {
      z = std::min(z, sq(c.length) - sq(x - c.x) - sq(y - c.y));
    }
    if (z > best) {
      best = z;
      bx = x;
      by = y;
    }
  };
  for (std::size_t i = 0; i < a.size(); ++i) {
    auto p = a[i];
    check(p.x, p.y);
    for (std::size_t j = 0; j < i; ++j) {
      auto q = a[j];
      F x = q.x - p.x, y = q.y - p.y, s = x * x + y * y;
      if (s == 0) {
        continue;
      }
      F d = (sq(p.length) - sq(q.length) + s) / 2;
      check(p.x + x * d / s, p.y + y * d / s);
      for (std::size_t k = 0; k < j; ++k) {
        F u = a[k].x - p.x, v = a[k].y - p.y, det = x * v - y * u;
        if (det == 0) {
          continue;
        }
        F e = (sq(p.length) - sq(a[k].length) + u * u + v * v) / 2;
        check(p.x + (d * v - e * y) / det, p.y + (x * e - u * d) / det);
      }
    }
  }
  F scale = 1;
  for (auto c : a) {
    scale = std::max(scale, sq(c.length));
  }
  if (best < -64 * std::numeric_limits<F>::epsilon() * scale) {
    return {};
  }
  return BalloonCeiling{bx, by, std::sqrt(std::max(F(0), best))};
}
} // namespace eez::daily::board
