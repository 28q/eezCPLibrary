// https://28q.github.io/eezCPLibrary/daily/algorithm/OpposedChuteBallExits.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpposedChuteBallExits.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<int> opposed_chute_ball_exits(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  std::vector<int> below(w), cur(w);
  for (int j = 0; j < w; ++j) {
    below[j] = j;
  }
  for (int i = h - 1; i >= 0; --i) {
    for (int j = 0; j < w; ++j) {
      auto d = a[i][j];
      if (d != 1 && d != -1) {
        throw std::invalid_argument("slope");
      }
      int k = j + d;
      cur[j] = k >= 0 && k < w && a[i][k] == d ? below[k] : -1;
    }
    cur.swap(below);
  }
  return below;
}
} // namespace eez::daily::board
