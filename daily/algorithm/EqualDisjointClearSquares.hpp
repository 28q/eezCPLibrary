// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualDisjointClearSquares.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualDisjointClearSquares.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ClearSquarePair {
  int side;
  Cell a, b;
};
inline std::optional<ClearSquarePair> equal_disjoint_clear_squares(const Bits &g) {
  auto [h, w] = detail::bits(g);
  Matrix d(h, std::vector<int>(w));
  for (int i = h - 1; i >= 0; --i) {
    for (int j = w - 1; j >= 0; --j) {
      if (g[i][j] == '1') {
        d[i][j] =
            1 +
            ((i + 1 < h && j + 1 < w) ? std::min({d[i + 1][j], d[i][j + 1], d[i + 1][j + 1]}) : 0);
      }
    }
  }
  auto possible = [&](int s) -> std::optional<ClearSquarePair> {
    Cell minr{h, 0}, maxr{-1, 0}, minc{0, w}, maxc{0, -1};
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (d[i][j] >= s) {
          Cell p{i, j};
          if (i < minr.r) {
            minr = p;
          }
          if (i > maxr.r) {
            maxr = p;
          }
          if (j < minc.c) {
            minc = p;
          }
          if (j > maxc.c) {
            maxc = p;
          }
        }
      }
    }
    if (maxr.r - minr.r >= s) {
      return ClearSquarePair{s, minr, maxr};
    }
    if (maxc.c - minc.c >= s) {
      return ClearSquarePair{s, minc, maxc};
    }
    return {};
  };
  int lo = 0, hi = std::min(h, w) + 1;
  while (lo + 1 < hi) {
    int m = (lo + hi) / 2;
    if (possible(m)) {
      lo = m;
    } else {
      hi = m;
    }
  }
  if (!lo) {
    return {};
  }
  return possible(lo);
}
} // namespace eez::daily::board
