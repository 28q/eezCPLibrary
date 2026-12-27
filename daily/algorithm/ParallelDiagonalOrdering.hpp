// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDiagonalOrdering.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelDiagonalOrdering.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix parallel_diagonal_ordering(Matrix a, bool lower_descending = false,
                                         bool upper_descending = false) {
  auto [h, w] = detail::shape(a);
  auto sort = [&](int r, int c, bool desc) {
    int n = std::min(h - r, w - c);
    std::vector<int> v;
    v.reserve(n);
    for (int i = 0; i < n; ++i) {
      v.push_back(a[r + i][c + i]);
    }
    std::sort(v.begin(), v.end());
    for (int i = 0; i < n; ++i) {
      a[r + i][c + i] = v[desc ? n - 1 - i : i];
    }
  };
  for (int r = 0; r < h; ++r) {
    sort(r, 0, lower_descending);
  }
  for (int c = 1; c < w; ++c) {
    sort(0, c, upper_descending);
  }
  return a;
}
} // namespace eez::daily::board
