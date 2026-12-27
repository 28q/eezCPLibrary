// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CooldownBatchShippingWait.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CooldownBatchShippingWait.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t cooldown_batch_shipping_wait(const std::vector<std::int64_t> &a, int k,
                                                 int gap) {
  if (k <= 0 || gap < 0 || !std::is_sorted(a.begin(), a.end())) {
    throw std::invalid_argument("invalid dispatch input");
  }
  if (!a.empty() && (a.front() < -1000000000000LL || a.back() > 1000000000000LL)) {
    throw std::out_of_range("arrival timestamp out of range");
  }
  if (a.empty() || !gap) {
    return 0;
  }
  if (a.size() > 250) {
    throw std::length_error("exact shipping DP supports 250 orders");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  std::vector<I> time, p(n + 1), v(n);
  for (int i = 0; i < n; ++i) {
    v[i] = I(a[i]) - a[0];
    p[i + 1] = p[i] + v[i];
    for (int j = 0; j < n; ++j) {
      time.push_back(v[i] + I(j) * gap);
    }
  }
  std::sort(time.begin(), time.end());
  time.erase(std::unique(time.begin(), time.end()), time.end());
  int D = (int)time.size();
  const I inf = std::numeric_limits<I>::max() / 4;
  std::vector<std::vector<I>> dp(D + 1, std::vector<I>(n + 1, inf));
  dp[0][0] = 0;
  int h = 0;
  for (int row = 1; row <= D; ++row) {
    I t = time[row - 1];
    while (h < row - 1 && time[h] <= t - gap) {
      ++h;
    }
    dp[row] = dp[row - 1];
    std::deque<int> q;
    auto key = [&](int s) { return dp[h][s] - I(s) * t + p[s]; };
    for (int j = 1; j <= n && v[j - 1] <= t; ++j) {
      int s = j - 1;
      while (!q.empty() && q.front() < j - k) {
        q.pop_front();
      }
      if (dp[h][s] != inf) {
        while (!q.empty() && key(q.back()) >= key(s)) {
          q.pop_back();
        }
        q.push_back(s);
      }
      if (!q.empty()) {
        dp[row][j] = std::min(dp[row][j], I(j) * t - p[j] + key(q.front()));
      }
    }
  }
  return dp[D][n];
}
} // namespace eez::daily
