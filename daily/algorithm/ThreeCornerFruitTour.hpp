// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCornerFruitTour.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCornerFruitTour.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t three_corner_fruit_tour(const Matrix &a) {
  auto [n, w] = detail::shape(a);
  if (!n || n != w) {
    throw std::invalid_argument("square");
  }
  std::int64_t diag = 0;
  for (int r = 0; r < n; ++r) {
    diag += a[r][r];
    for (auto x : a[r]) {
      if (x < 0) {
        throw std::invalid_argument("negative fruit");
      }
    }
  }
  auto half = [&](bool transpose) {
    std::vector<std::int64_t> prev(n, -1), next(n, -1);
    prev[n - 1] = n == 1 ? 0 : (transpose ? a[n - 1][0] : a[0][n - 1]);
    for (int r = 1; r < n; ++r) {
      std::fill(next.begin(), next.end(), -1);
      for (int c = r; c < n; ++c) {
        auto best = prev[c];
        if (c > 0) {
          best = std::max(best, prev[c - 1]);
        }
        if (c + 1 < n) {
          best = std::max(best, prev[c + 1]);
        }
        if (best >= 0) {
          next[c] = best + (r == c ? 0 : transpose ? a[c][r] : a[r][c]);
        }
      }
      prev.swap(next);
    }
    return prev[n - 1];
  };
  return diag + half(false) + half(true);
}
} // namespace eez::daily::board
