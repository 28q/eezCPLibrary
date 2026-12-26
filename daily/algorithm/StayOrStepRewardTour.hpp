// https://28q.github.io/eezCPLibrary/daily/algorithm/StayOrStepRewardTour.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StayOrStepRewardTour.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t stay_or_step_reward_tour(const Matrix &a, Cell p, std::uint64_t k) {
  auto [h, w] = detail::shape(a);
  if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || k > 4000000000ULL) {
    throw std::invalid_argument("start or step limit");
  }
  if (!k) {
    return 0;
  }
  int n = h * w, t = static_cast<int>(std::min<std::uint64_t>(k, n - 1));
  constexpr auto low = std::numeric_limits<std::int64_t>::min();
  std::vector<std::int64_t> dp(n, low);
  dp[p.r * w + p.c] = 0;
  for (int u = 0; u < t; ++u) {
    std::vector<std::int64_t> next(n, low);
    for (int v = 0; v < n; ++v) {
      auto score = dp[v];
      for (int d = 0; d < 4; ++d) {
        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
        if (r >= 0 && r < h && c >= 0 && c < w) {
          score = std::max(score, dp[r * w + c]);
        }
      }
      if (score != low) {
        next[v] = score + a[v / w][v % w];
      }
    }
    dp = std::move(next);
  }
  auto ans = low;
  for (int v = 0; v < n; ++v) {
    if (dp[v] != low) {
      ans = std::max(ans, dp[v] + static_cast<std::int64_t>(k - t) * a[v / w][v % w]);
    }
  }
  return ans;
}
} // namespace eez::daily::board
