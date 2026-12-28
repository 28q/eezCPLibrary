// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroLineSnapshot.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroLineSnapshot.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline void zero_line_snapshot(Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h == 0 || w == 0) {
    return;
  }
  bool row = false, col = false;
  for (int j = 0; j < w; ++j) {
    row |= a[0][j] == 0;
  }
  for (int i = 0; i < h; ++i) {
    col |= a[i][0] == 0;
  }
  for (int i = 1; i < h; ++i) {
    for (int j = 1; j < w; ++j) {
      if (!a[i][j]) {
        a[i][0] = a[0][j] = 0;
      }
    }
  }
  for (int i = 1; i < h; ++i) {
    for (int j = 1; j < w; ++j) {
      if (!a[i][0] || !a[0][j]) {
        a[i][j] = 0;
      }
    }
  }
  if (col) {
    for (int i = 0; i < h; ++i) {
      a[i][0] = 0;
    }
  }
  if (row) {
    std::fill(a[0].begin(), a[0].end(), 0);
  }
}
} // namespace eez::daily::board
