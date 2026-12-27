// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictGridPeakSearch.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictGridPeakSearch.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Cell> strict_grid_peak_search(const Matrix &a,
                                                   bool check_precondition = false) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    return std::nullopt;
  }
  if (check_precondition) {
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if ((r && a[r][c] == a[r - 1][c]) || (c && a[r][c] == a[r][c - 1])) {
          throw std::invalid_argument("equal neighbors");
        }
      }
    }
  }
  bool tran = w > h;
  int n = tran ? w : h, len = tran ? h : w;
  auto value = [&](int i, int j) { return tran ? a[j][i] : a[i][j]; };
  int lo = 0, hi = n - 1;
  while (lo <= hi) {
    int i = lo + (hi - lo) / 2, j = 0;
    for (int s = 1; s < len; ++s) {
      if (value(i, s) > value(i, j)) {
        j = s;
      }
    }
    int v = value(i, j);
    if (i && value(i - 1, j) > v) {
      hi = i - 1;
      continue;
    }
    if (i + 1 < n && value(i + 1, j) > v) {
      lo = i + 1;
      continue;
    }
    Cell p = tran ? Cell{j, i} : Cell{i, j};
    for (int d = 0; d < 4; ++d) {
      int r = p.r + detail::dr[d], c = p.c + detail::dc[d];
      if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] >= v) {
        throw std::invalid_argument("not strict");
      }
    }
    return p;
  }
  throw std::invalid_argument("failed peak precondition");
}
} // namespace eez::daily::board
