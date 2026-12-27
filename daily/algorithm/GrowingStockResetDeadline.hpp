// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingStockResetDeadline.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingStockResetDeadline.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<int> growing_stock_reset_deadline(std::vector<std::pair<int, int>> a,
                                                       std::int64_t limit) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = int(a.size());
  I A = 0, B = 0;
  for (auto [x, b] : a) {
    if (x < 0 || b < 0) {
      throw std::invalid_argument("negative stock or growth");
    }
    A += x;
    B += b;
  }
  if (A <= limit) {
    return 0;
  }
  if (limit < 0) {
    return std::nullopt;
  }
  if (n && B > (std::numeric_limits<I>::max() - A) / n) {
    throw std::overflow_error("stock accumulation domain");
  }
  std::sort(a.begin(), a.end(), [](auto x, auto y) { return x.second < y.second; });
  std::vector<I> dp(n + 1, -1);
  dp[0] = 0;
  int used = 0;
  for (auto [x, b] : a) {
    ++used;
    for (int k = used; k > 0; --k) {
      if (dp[k - 1] >= 0) {
        dp[k] = std::max(dp[k], dp[k - 1] + x + I(k) * b);
      }
    }
  }
  for (int t = 1; t <= n; ++t) {
    if (A + I(t) * B - dp[t] <= limit) {
      return t;
    }
  }
  return std::nullopt;
}
} // namespace eez::daily
