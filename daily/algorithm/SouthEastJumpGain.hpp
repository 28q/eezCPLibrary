// https://28q.github.io/eezCPLibrary/daily/algorithm/SouthEastJumpGain.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SouthEastJumpGain.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SouthEastGain {
  std::int64_t gain;
  Cell from, to;
};
inline std::optional<SouthEastGain> south_east_jump_gain(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  std::vector<Cell> prefix(w, {-1, -1});
  auto mincell = [&](Cell u, Cell v) {
    if (u.r < 0) {
      return v;
    }
    if (v.r < 0) {
      return u;
    }
    return a[u.r][u.c] <= a[v.r][v.c] ? u : v;
  };
  std::optional<SouthEastGain> z;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      Cell p{i, j}, m = mincell(prefix[j], j ? prefix[j - 1] : Cell{-1, -1});
      if (m.r >= 0) {
        auto v = std::int64_t(a[i][j]) - a[m.r][m.c];
        if (!z || v > z->gain) {
          z = SouthEastGain{v, m, p};
        }
      }
      prefix[j] = mincell(m, p);
    }
  }
  return z;
}
} // namespace eez::daily::board
