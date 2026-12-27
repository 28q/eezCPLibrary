// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthoconvexAltitudePartition.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthoconvexAltitudePartition.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> orthoconvex_altitude_partition(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h * w < 2) {
    return std::nullopt;
  }
  using I = std::int64_t;
  I mn = a[0][0], mx = mn;
  for (auto &row : a) {
    for (int x : row) {
      mn = std::min(mn, I(x));
      mx = std::max(mx, I(x));
    }
  }
  auto ok = [&](I t) {
    if (mx - mn <= t) {
      return true;
    }
    for (int f = 0; f < 4; ++f) {
      int bound = w;
      bool good = true;
      for (int i = 0; i < h && good; ++i) {
        int r = (f & 1) ? h - 1 - i : i;
        for (int j = 0; j < w; ++j) {
          I x = a[r][(f & 2) ? w - 1 - j : j];
          if (x > mn + t) {
            bound = std::min(bound, j);
          }
          if (j >= bound && x < mx - t) {
            good = false;
            break;
          }
        }
      }
      if (good) {
        return true;
      }
    }
    return false;
  };
  I l = -1, r = mx - mn;
  while (r - l > 1) {
    I m = l + (r - l) / 2;
    if (ok(m)) {
      r = m;
    } else {
      l = m;
    }
  }
  return r;
}
} // namespace eez::daily::board
