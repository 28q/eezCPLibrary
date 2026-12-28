// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColumnDescent.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColumnDescent.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ColumnDescent {
  std::int64_t value;
  std::vector<int> columns;
};
inline std::optional<ColumnDescent> distinct_column_descent(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h) {
    return ColumnDescent{0, {}};
  }
  if (!w || (w == 1 && h > 1)) {
    return {};
  }
  std::vector<std::int64_t> d(a[0].begin(), a[0].end()), e(w);
  std::vector<std::pair<int, int>> best(h);
  for (int i = 0; i < h; ++i) {
    int m = -1, s = -1;
    for (int j = 0; j < w; ++j) {
      if (m < 0 || d[j] < d[m]) {
        s = m;
        m = j;
      } else if (s < 0 || d[j] < d[s]) {
        s = j;
      }
    }
    best[i] = {m, s};
    if (i + 1 < h) {
      for (int j = 0; j < w; ++j) {
        e[j] = d[j == m ? s : m] + a[i + 1][j];
      }
      d.swap(e);
    }
  }
  int j = best.back().first;
  ColumnDescent z{d[j], std::vector<int>(h)};
  for (int i = h - 1; i >= 0; --i) {
    z.columns[i] = j;
    if (i) {
      j = j == best[i - 1].first ? best[i - 1].second : best[i - 1].first;
    }
  }
  return z;
}
} // namespace eez::daily::board
