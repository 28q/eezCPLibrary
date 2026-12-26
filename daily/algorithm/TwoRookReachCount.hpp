// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRookReachCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRookReachCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t two_rook_reach_count(int h, int w, const std::vector<Cell> &blocked) {
  if (h <= 0 || w <= 0 || h == std::numeric_limits<int>::max() ||
      w == std::numeric_limits<int>::max()) {
    throw std::invalid_argument("size");
  }
  std::vector<int> row(h, w), col(w, h);
  for (auto p : blocked) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || (p.r == 0 && p.c == 0)) {
      throw std::invalid_argument("obstacle");
    }
    row[p.r] = std::min(row[p.r], p.c);
    col[p.c] = std::min(col[p.c], p.r);
  }
  std::vector<std::vector<int>> expire(h);
  std::vector<int> bit(std::size_t(w) + 1);
  auto add = [&](int j, int d) {
    for (std::size_t i = std::size_t(j) + 1; i < bit.size(); i += i & -i) {
      bit[i] += d;
    }
  };
  auto sum = [&](int end) {
    int v = 0;
    for (int i = end; i; i -= i & -i) {
      v += bit[i];
    }
    return v;
  };
  std::int64_t ans = 0;
  for (int c = 0; c < row[0]; ++c) {
    ans += col[c];
    add(c, 1);
    if (col[c] < h) {
      expire[col[c]].push_back(c);
    }
  }
  for (int r = 0; r < col[0]; ++r) {
    for (int c : expire[r]) {
      add(c, -1);
    }
    ans += row[r] - sum(row[r]);
  }
  return ans;
}
} // namespace eez::daily::board
