// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedLossWaiverPath.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedLossWaiverPath.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> budgeted_loss_waiver_path(const Matrix &a, int k) {
  auto [h, w] = detail::shape(a);
  if (k < 0) {
    throw std::invalid_argument("budget");
  }
  if (!h || !w) {
    return std::nullopt;
  }
  k = std::min<std::int64_t>(k, std::int64_t(h) + w - 1);
  using I = std::int64_t;
  const I bad = std::numeric_limits<I>::min();
  if (std::int64_t(w) * (I(k) + 1) > 20000000) {
    throw std::length_error("states");
  }
  std::vector<std::vector<I>> dp(w, std::vector<I>(k + 1, bad));
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int v = a[r][c];
      if (!r && !c) {
        dp[c][0] = v;
        if (v < 0 && k) {
          dp[c][1] = 0;
        }
        continue;
      }
      for (int j = k; j >= 0; --j) {
        I old = std::max(dp[c][j], c ? dp[c - 1][j] : bad), keep = old == bad ? bad : old + v;
        if (j && v < 0) {
          keep = std::max(keep, std::max(dp[c][j - 1], c ? dp[c - 1][j - 1] : bad));
        }
        dp[c][j] = keep;
      }
    }
  }
  return *std::max_element(dp.back().begin(), dp.back().end());
}
} // namespace eez::daily::board
