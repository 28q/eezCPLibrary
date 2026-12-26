// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteLifeGeneration.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteLifeGeneration.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Bits finite_life_generation(Bits g) {
  auto [h, w] = detail::bits(g);
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int alive = 0;
      for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
          if (dr || dc) {
            int r = i + dr, c = j + dc;
            if (r >= 0 && r < h && c >= 0 && c < w) {
              alive += (g[r][c] - '0') & 1;
            }
          }
        }
      }
      auto &x = g[i][j];
      bool old = x == '1';
      if (alive == 3 || (old && alive == 2)) {
        x = char(x + 2);
      }
    }
  }
  for (auto &row : g) {
    for (char &x : row) {
      x = static_cast<char>('0' + (x - '0') / 2);
    }
  }
  return g;
}
} // namespace eez::daily::board
