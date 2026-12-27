// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowMonotoneWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowMonotoneWindow.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoRowMonotonePlan {
  int l, r;
  std::vector<int> row;
};
inline TwoRowMonotonePlan two_row_monotone_window(const std::vector<std::array<int, 2>> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<std::array<int, 2>> par(n);
  std::array<int, 2> len{};
  int best = 0, end = 0, side = 0;
  for (int i = 0; i < n; ++i) {
    std::array<int, 2> w{1, 1};
    for (int j = 0; j < 2; ++j) {
      par[i][j] = -1;
      if (i) {
        for (int t = 0; t < 2; ++t) {
          if (a[i - 1][t] <= a[i][j] && len[t] + 1 > w[j]) {
            w[j] = len[t] + 1;
            par[i][j] = t;
          }
        }
      }
      if (w[j] > best) {
        best = w[j];
        end = i + 1;
        side = j;
      }
    }
    len = w;
  }
  TwoRowMonotonePlan q{end - best, end, {}};
  int p = side;
  for (int j = end - 1; j >= q.l; --j) {
    q.row.push_back(p);
    p = par[j][p];
  }
  std::reverse(q.row.begin(), q.row.end());
  return q;
}
} // namespace eez::daily
