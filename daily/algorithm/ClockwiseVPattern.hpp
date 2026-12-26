// https://28q.github.io/eezCPLibrary/daily/algorithm/ClockwiseVPattern.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClockwiseVPattern.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline int clockwise_v_pattern(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  for (auto const &row : a) {
    for (int x : row) {
      if (x < 0 || x > 2) {
        throw std::invalid_argument("cell");
      }
    }
  }
  int n = h * w;
  constexpr int dr[] = {1, 1, -1, -1}, dc[] = {1, -1, -1, 1};
  std::array<std::vector<int>, 4> direct;
  for (auto &v : direct) {
    v.assign(n, 1);
  }
  std::vector<int> bent(n, 1);
  int best = 0;
  auto step = [&](int r, int c, int d) {
    int y = r + dr[d], x = c + dc[d];
    if (y < 0 || y >= h || x < 0 || x >= w || a[y][x] != (a[r][c] == 2 ? 0 : 2)) {
      return -1;
    }
    return y * w + x;
  };
  for (int mode = 0; mode < 2; ++mode) {
    for (int d = 0; d < 4; ++d) {
      for (int t = 0; t < h; ++t) {
        int r = dr[d] > 0 ? h - 1 - t : t;
        for (int c = 0; c < w; ++c) {
          int v = r * w + c, j = step(r, c, d);
          if (!mode) {
            direct[d][v] = 1 + (j >= 0 ? direct[d][j] : 0);
          } else {
            int e = (d + 1) % 4, jj = step(r, c, e);
            bent[v] = 1 + std::max(j >= 0 ? bent[j] : 0, jj >= 0 ? direct[e][jj] : 0);
            if (a[r][c] == 1) {
              best = std::max(best, bent[v]);
            }
          }
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
