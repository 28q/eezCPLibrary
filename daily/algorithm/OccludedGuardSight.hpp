// https://28q.github.io/eezCPLibrary/daily/algorithm/OccludedGuardSight.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccludedGuardSight.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct GuardSight {
  int blind;
  Matrix directions;
};
inline GuardSight occluded_guard_sight(const Bits &g) {
  auto [h, w] = detail::shape(g);
  GuardSight z{0, Matrix(h, std::vector<int>(w))};
  auto sweep = [&](int r, int c, int d) {
    bool guard = false;
    while (r >= 0 && r < h && c >= 0 && c < w) {
      char x = g[r][c];
      if (x == 'G') {
        guard = true;
      } else if (x == '#') {
        guard = false;
      } else if (x != '.') {
        throw std::invalid_argument("cell");
      } else if (guard) {
        z.directions[r][c] |= 1 << d;
      }
      r += detail::dr[d];
      c += detail::dc[d];
    }
  };
  for (int r = 0; r < h; ++r) {
    sweep(r, 0, 1);
    sweep(r, w - 1, 3);
  }
  for (int c = 0; c < w; ++c) {
    sweep(0, c, 2);
    sweep(h - 1, c, 0);
  }
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      z.blind += g[i][j] == '.' && !z.directions[i][j];
    }
  }
  return z;
}
} // namespace eez::daily::board
