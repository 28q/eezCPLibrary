// https://28q.github.io/eezCPLibrary/daily/algorithm/SelectiveExitBarriers.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectiveExitBarriers.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Bits> selective_exit_barriers(Bits g) {
  auto [h, w] = detail::shape(g);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  auto near = [&](int i, int j, auto f) {
    for (int d = 0; d < 4; ++d) {
      int r = i + detail::dr[d], c = j + detail::dc[d];
      if (r >= 0 && r < h && c >= 0 && c < w) {
        f(r, c);
      }
    }
  };
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      char s = g[i][j];
      if (s != '#' && s != '.' && s != 'B' && s != 'G') {
        throw std::invalid_argument("cell");
      }
      if (s == 'B') {
        near(i, j, [&](int r, int c) {
          if (g[r][c] == '.') {
            g[r][c] = '#';
          }
        });
      }
    }
  }
  std::vector<bool> seen(h * w);
  std::queue<Cell> q;
  if (g.back().back() != '#') {
    q.push({h - 1, w - 1});
    seen.back() = true;
  }
  while (!q.empty()) {
    auto [i, j] = q.front();
    q.pop();
    near(i, j, [&](int r, int c) {
      if (!seen[r * w + c] && g[r][c] != '#') {
        seen[r * w + c] = true;
        q.push({r, c});
      }
    });
  }
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if ((g[i][j] == 'B' && seen[i * w + j]) || (g[i][j] == 'G' && !seen[i * w + j])) {
        return std::nullopt;
      }
    }
  }
  return g;
}
} // namespace eez::daily::board
