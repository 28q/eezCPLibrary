// https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRankCanvas.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRankCanvas.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix unequal_neighbor_rank_canvas(int h, int w) {
  if (h < 2 || w < 2) {
    throw std::invalid_argument("side below two");
  }
  if (std::int64_t(h) * w >= std::numeric_limits<int>::max()) {
    throw std::length_error("board");
  }
  Matrix z(h, std::vector<std::int32_t>(w));
  int t = 0;
  for (int p = 0; p < 2; ++p) {
    for (int r = p; r < h; r += 2) {
      for (int c = 0; c < w; ++c) {
        z[r][c] = ++t;
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
