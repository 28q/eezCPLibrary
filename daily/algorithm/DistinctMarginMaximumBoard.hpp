// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctMarginMaximumBoard.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctMarginMaximumBoard.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Matrix> distinct_margin_maximum_board(const std::vector<int> &row,
                                                           const std::vector<int> &col) {
  if (row.empty() || col.empty() ||
      row.size() > std::size_t(std::numeric_limits<int>::max() - 1) / col.size()) {
    throw std::invalid_argument("dimensions");
  }
  int h = row.size(), w = col.size(), S = h * w;
  std::vector<int> rr(S + 1, -1), cc(S + 1, -1), activeR, activeC;
  for (int r = 0; r < h; ++r) {
    int x = row[r];
    if (x < 1 || x > S || rr[x] >= 0) {
      return std::nullopt;
    }
    rr[x] = r;
  }
  for (int c = 0; c < w; ++c) {
    int x = col[c];
    if (x < 1 || x > S || cc[x] >= 0) {
      return std::nullopt;
    }
    cc[x] = c;
  }
  std::vector<Cell> avail;
  Matrix a(h, std::vector<std::int32_t>(w));
  for (int x = S; x > 0; --x) {
    int r = rr[x], c = cc[x];
    if (r >= 0) {
      if (c < 0 && activeC.empty()) {
        return std::nullopt;
      }
      for (int j : activeC) {
        avail.push_back({r, j});
      }
    }
    if (c >= 0) {
      if (r < 0 && activeR.empty()) {
        return std::nullopt;
      }
      for (int i : activeR) {
        avail.push_back({i, c});
      }
    }
    if (r >= 0 && c >= 0) {
      a[r][c] = x;
    } else {
      if (avail.empty()) {
        return std::nullopt;
      }
      Cell v = avail.back();
      avail.pop_back();
      a[v.r][v.c] = x;
    }
    if (r >= 0) {
      activeR.push_back(r);
    }
    if (c >= 0) {
      activeC.push_back(c);
    }
  }
  return a;
}
} // namespace eez::daily::board
