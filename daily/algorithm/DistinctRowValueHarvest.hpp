// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctRowValueHarvest.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctRowValueHarvest.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DistinctRowHarvest {
  std::int64_t score;
  std::vector<Cell> cells;
};
inline DistinctRowHarvest distinct_row_value_harvest(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h > 12 || w > 100) {
    throw std::length_error("row-harvest size");
  }
  std::map<int, std::vector<Cell>> groups;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] > 0) {
        auto &v = groups[a[r][c]];
        if (v.empty() || v.back().r != r) {
          v.push_back({r, c});
        }
      }
    }
  }
  int M = 1 << h;
  std::vector<std::int64_t> dp(M, -1);
  dp[0] = 0;
  std::vector<std::vector<signed char>> take;
  for (auto &[value, opts] : groups) {
    auto next = dp;
    take.emplace_back(M, -1);
    for (int mask = 0; mask < M; ++mask) {
      if (dp[mask] >= 0) {
        for (auto p : opts) {
          if (!(mask >> p.r & 1)) {
            int t = mask | 1 << p.r;
            if (dp[mask] + value > next[t]) {
              next[t] = dp[mask] + value;
              take.back()[t] = static_cast<signed char>(p.r);
            }
          }
        }
      }
    }
    dp.swap(next);
  }
  int m = std::max_element(dp.begin(), dp.end()) - dp.begin();
  DistinctRowHarvest out{dp[m], {}};
  int i = take.size();
  for (auto it = groups.rbegin(); it != groups.rend(); ++it) {
    int r = take[--i][m];
    if (r < 0) {
      continue;
    }
    for (auto p : it->second) {
      if (p.r == r) {
        out.cells.push_back(p);
        break;
      }
    }
    m ^= 1 << r;
  }
  return out;
}
} // namespace eez::daily::board
