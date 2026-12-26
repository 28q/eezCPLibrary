// https://28q.github.io/eezCPLibrary/daily/algorithm/CandyCrossTotals.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CandyCrossTotals.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t candy_cross_totals(int h, int w, const std::vector<Cell> &marks, int k) {
  if (h < 1 || w < 1 || k < 0 ||
      marks.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - 1)) {
    throw std::invalid_argument("dimensions/count");
  }
  std::vector<int> row(h), col(w);
  std::vector<std::pair<int, int>> seen;
  for (auto p : marks) {
    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w) {
      throw std::invalid_argument("mark");
    }
    ++row[p.r];
    ++col[p.c];
    seen.emplace_back(p.r, p.c);
  }
  std::sort(seen.begin(), seen.end());
  if (std::adjacent_find(seen.begin(), seen.end()) != seen.end()) {
    throw std::invalid_argument("duplicate mark");
  }
  int p = static_cast<int>(marks.size());
  std::vector<int> freq(std::size_t(p) + 1);
  for (int x : col) {
    ++freq[x];
  }
  std::int64_t ans = 0;
  for (int x : row) {
    if (k >= x && k - x <= p) {
      ans += freq[k - x];
    }
  }
  for (auto q : marks) {
    auto x = std::int64_t(row[q.r]) + col[q.c];
    ans += (x == std::int64_t(k) + 1) - (x == k);
  }
  return ans;
}
} // namespace eez::daily::board
