// https://28q.github.io/eezCPLibrary/daily/algorithm/CenteredUniformSquareIndex.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CenteredUniformSquareIndex.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix centered_uniform_square_index(const Bits &g) {
  auto [h, w] = detail::shape(g);
  Matrix z(h, std::vector<int>(w, -1));
  std::vector<int> q;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      bool edge = false;
      for (int i = r - 1; i <= r + 1; ++i) {
        for (int j = c - 1; j <= c + 1; ++j) {
          if (i < 0 || i >= h || j < 0 || j >= w || g[i][j] != g[r][c]) {
            edge = true;
          }
        }
      }
      if (edge) {
        z[r][c] = 1;
        q.push_back(r * w + c);
      }
    }
  }
  for (std::size_t p = 0; p < q.size(); ++p) {
    int r = q[p] / w, c = q[p] % w;
    for (int i = std::max(0, r - 1); i <= std::min(h - 1, r + 1); ++i) {
      for (int j = std::max(0, c - 1); j <= std::min(w - 1, c + 1); ++j) {
        if (g[i][j] == g[r][c] && z[i][j] < 0) {
          z[i][j] = z[r][c] + 2;
          q.push_back(i * w + j);
        }
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
