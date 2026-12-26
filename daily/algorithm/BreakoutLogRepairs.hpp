#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreakoutLogRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BreakoutLogRepairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> breakout_log_repairs(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x < -1) {
      throw std::invalid_argument("negative day record");
    }
  }
  int n = static_cast<int>(a.size()), inf = n + 1;
  std::vector<int> dp(n + 1, inf), ans(n + 1, -1);
  dp[0] = 0;
  if (n == 0) {
    ans[0] = 0;
    return ans;
  }
  for (int k = 1; k <= n; ++k) {
    std::vector<int> nx(n + 1, inf);
    for (int j = k - 1; j < n; ++j) {
      if (dp[j] != inf) {
        int cost = dp[j];
        for (int i = j; i < n; ++i) {
          cost += a[i] != -1 && a[i] != i - j;
          nx[i + 1] = std::min(nx[i + 1], cost);
        }
      }
    }
    dp.swap(nx);
    ans[k] = dp[n];
  }
  return ans;
}
} // namespace eez::daily
