// https://28q.github.io/eezCPLibrary/daily/algorithm/PaintedSkylineBoundaryScore.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaintedSkylineBoundaryScore.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t painted_skyline_boundary_score(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h > 200 || w > 200) {
    throw std::length_error("skyline");
  }
  if (!h || !w) {
    return 0;
  }
  using I = std::int64_t;
  I neg = INT64_MIN / 2;
  int m = h + 1;
  std::vector<I> dp(m * m, neg), next(m * m), pre(m), suf(m + 1), p(m);
  for (int y = 0; y < m; ++y) {
    dp[y] = 0;
  }
  for (int c = 0; c < w; ++c) {
    for (int r = 0; r < h; ++r) {
      p[r + 1] = p[r] + a[r][c];
    }
    for (int y = 0; y < m; ++y) {
      for (int x = 0; x < m; ++x) {
        pre[x] = std::max(x ? pre[x - 1] : neg, dp[x * m + y]);
      }
      suf[m] = neg;
      for (int x = h; x >= 0; --x) {
        suf[x] = std::max(suf[x + 1], dp[x * m + y] + p[std::max(x, y)]);
      }
      for (int z = 0; z < m; ++z) {
        next[y * m + z] = std::max(pre[z] + p[std::max(y, z)], suf[z + 1]) - p[y];
      }
    }
    dp.swap(next);
  }
  I best = 0;
  for (int y = 0; y < m; ++y) {
    best = std::max(best, dp[y * m]);
  }
  return best;
}
} // namespace eez::daily::board
