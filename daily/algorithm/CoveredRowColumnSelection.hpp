// https://28q.github.io/eezCPLibrary/daily/algorithm/CoveredRowColumnSelection.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoveredRowColumnSelection.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<int, std::vector<int>> covered_row_column_selection(const Bits &a, int k) {
  auto [h, w] = detail::bits(a);
  if (k < 0 || k > w) {
    throw std::invalid_argument("column budget");
  }
  if (w > 22) {
    throw std::length_error("subset width");
  }
  int M = 1 << w;
  std::vector<int> dp(M);
  for (auto &row : a) {
    int m = 0;
    for (int i = 0; i < w; ++i) {
      if (row[i] == '1') {
        m |= 1 << i;
      }
    }
    ++dp[m];
  }
  for (int i = 0; i < w; ++i) {
    for (int m = 0; m < M; ++m) {
      if (m >> i & 1) {
        dp[m] += dp[m ^ (1 << i)];
      }
    }
  }
  int v = -1, bm = 0;
  for (int m = 0; m < M; ++m) {
    if (std::popcount(unsigned(m)) == k && dp[m] > v) {
      v = dp[m];
      bm = m;
    }
  }
  std::vector<int> cols;
  for (int i = 0; i < w; ++i) {
    if (bm >> i & 1) {
      cols.push_back(i);
    }
  }
  return {v, cols};
}
} // namespace eez::daily::board
