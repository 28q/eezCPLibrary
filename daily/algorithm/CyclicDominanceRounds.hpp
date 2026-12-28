// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDominanceRounds.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicDominanceRounds.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CyclicDominanceResult {
  Matrix board;
  int changing_rounds;
};
inline CyclicDominanceResult cyclic_dominance_rounds(Matrix g, int k, int rounds) {
  auto [h, w] = detail::shape(g);
  if (k <= 0 || rounds < 0) {
    throw std::invalid_argument("colors/rounds");
  }
  for (auto &r : g) {
    for (int x : r) {
      if (x < 0 || x >= k) {
        throw std::invalid_argument("color");
      }
    }
  }
  Matrix z = g;
  int done = 0;
  for (; done < rounds; ++done) {
    bool change = false;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        int x = g[i][j], p = x ? x - 1 : k - 1;
        z[i][j] = x;
        for (int d = 0; d < 4; ++d) {
          int r = i + detail::dr[d], c = j + detail::dc[d];
          if (r >= 0 && r < h && c >= 0 && c < w && g[r][c] == p) {
            z[i][j] = p;
            change |= x != p;
            break;
          }
        }
      }
    }
    if (!change) {
      break;
    }
    z.swap(g);
  }
  return {std::move(g), done};
}
} // namespace eez::daily::board
