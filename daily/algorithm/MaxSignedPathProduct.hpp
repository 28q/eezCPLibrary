// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxSignedPathProduct.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxSignedPathProduct.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> max_signed_path_product(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h < 1 || w < 1 || h > 15 || w > 15) {
    throw std::invalid_argument("board limit");
  }
  using P = std::pair<std::int64_t, std::int64_t>;
  std::vector<P> dp(w);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int x = a[r][c];
      if (x < -4 || x > 4) {
        throw std::invalid_argument("entry limit");
      }
      if (!r && !c) {
        dp[c] = {x, x};
        continue;
      }
      P range = r ? dp[c] : dp[c - 1];
      if (r && c) {
        range.first = std::min(range.first, dp[c - 1].first);
        range.second = std::max(range.second, dp[c - 1].second);
      }
      auto p = range.first * x, q = range.second * x;
      dp[c] = {std::min(p, q), std::max(p, q)};
    }
  }
  if (dp.back().second < 0) {
    return std::nullopt;
  }
  return dp.back().second;
}
} // namespace eez::daily::board
