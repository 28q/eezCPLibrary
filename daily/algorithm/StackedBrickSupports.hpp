// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedBrickSupports.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedBrickSupports.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <numeric>
namespace eez::daily::board {
struct BrickSupports {
  std::vector<std::int64_t> bottom, top;
  std::vector<std::vector<int>> below;
  std::vector<int> safe;
};
inline BrickSupports stacked_brick_supports(const std::vector<std::array<int, 6>> &b) {
  if (b.size() > std::size_t(INT32_MAX)) {
    throw std::length_error("bricks");
  }
  int n = b.size();
  std::vector<int> order(n);
  std::iota(order.begin(), order.end(), 0);
  for (auto a : b) {
    if (a[0] > a[3] || a[1] > a[4] || a[2] > a[5] || a[2] < 1) {
      throw std::invalid_argument("brick");
    }
  }
  std::sort(order.begin(), order.end(), [&](int i, int j) { return b[i][2] < b[j][2]; });
  BrickSupports z;
  z.bottom.resize(n);
  z.top.resize(n);
  z.below.resize(n);
  std::vector<bool> safe(n, true);
  for (int p = 0; p < n; ++p) {
    int i = order[p];
    std::int64_t level = 0;
    for (int t = 0; t < p; ++t) {
      int j = order[t];
      if (b[i][0] > b[j][3] || b[j][0] > b[i][3] || b[i][1] > b[j][4] || b[j][1] > b[i][4]) {
        continue;
      }
      if (b[j][5] >= b[i][2]) {
        throw std::invalid_argument("overlapping bricks");
      }
      if (z.top[j] > level) {
        level = z.top[j];
        z.below[i].clear();
      }
      if (z.top[j] == level) {
        z.below[i].push_back(j);
      }
    }
    z.bottom[i] = level + 1;
    z.top[i] = level + 1 + (std::int64_t(b[i][5]) - b[i][2]);
    std::sort(z.below[i].begin(), z.below[i].end());
    if (z.below[i].size() == 1) {
      safe[z.below[i][0]] = false;
    }
  }
  for (int i = 0; i < n; ++i) {
    if (safe[i]) {
      z.safe.push_back(i);
    }
  }
  return z;
}
} // namespace eez::daily::board
