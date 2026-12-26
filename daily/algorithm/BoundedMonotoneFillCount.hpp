#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedMonotoneFillCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedMonotoneFillCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline int bounded_monotone_fill_count(const std::vector<std::pair<int, int>> &a, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("invalid modulus");
  }
  if (a.empty()) {
    return 1 % mod;
  }
  int lo = a[0].first, hi = a[0].second;
  for (auto [x, y] : a) {
    if (x > y) {
      throw std::invalid_argument("reversed band");
    }
    lo = std::min(lo, x);
    hi = std::max(hi, y);
  }
  auto width = std::int64_t(hi) - lo + 1;
  if (width > 1000000) {
    throw std::length_error("value span too wide");
  }
  std::vector<int> dp(static_cast<std::size_t>(width));
  dp[0] = 1 % mod;
  for (auto [l, r] : a) {
    int pref = 0;
    for (int j = 0; j < static_cast<int>(width); ++j) {
      pref = static_cast<int>((std::int64_t(pref) + dp[j]) % mod);
      auto v = std::int64_t(lo) + j;
      dp[j] = l <= v && v <= r ? pref : 0;
    }
  }
  int ans = 0;
  for (int v : dp) {
    ans = static_cast<int>((std::int64_t(ans) + v) % mod);
  }
  return ans;
}
} // namespace eez::daily
