// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleMinimumCutReward.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleMinimumCutReward.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t rectangle_minimum_cut_reward(const Matrix &a) {
  auto [H, W] = detail::shape(a);
  if (H > 40 || W > 40) {
    throw std::length_error("rectangle DP");
  }
  if (!H || !W) {
    return 0;
  }
  using I = std::int64_t;
  auto ix = [&](int r, int c, int v, int u) { return ((r * W + c) * H + v) * W + u; };
  int n = H * W * H * W;
  std::vector<int> mn(n);
  std::vector<I> dp(n);
  for (int h = 1; h <= H; ++h) {
    for (int w = 1; w <= W; ++w) {
      for (int r = 0; r + h <= H; ++r) {
        for (int c = 0; c + w <= W; ++c) {
          int v = r + h - 1, u = c + w - 1, i = ix(r, c, v, u);
          mn[i] = a[v][u];
          if (h > 1) {
            mn[i] = std::min(mn[i], mn[ix(r, c, v - 1, u)]);
          }
          if (w > 1) {
            mn[i] = std::min(mn[i], mn[ix(r, c, v, u - 1)]);
          }
          if (h == 1 && w == 1) {
            continue;
          }
          I best = INT64_MIN;
          for (int y = r; y < v; ++y) {
            best = std::max(best, dp[ix(r, c, y, u)] + dp[ix(y + 1, c, v, u)]);
          }
          for (int x = c; x < u; ++x) {
            best = std::max(best, dp[ix(r, c, v, x)] + dp[ix(r, x + 1, v, u)]);
          }
          dp[i] = best + mn[i];
        }
      }
    }
  }
  return dp[ix(0, 0, H - 1, W - 1)];
}
} // namespace eez::daily::board
