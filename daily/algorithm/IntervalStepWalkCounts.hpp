// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalStepWalkCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStepWalkCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> interval_step_walk_counts(int n, std::vector<std::pair<int, int>> ranges,
                                                  int mod = 998244353) {
  if (n < 0 || mod <= 0) {
    throw std::invalid_argument("invalid walk domain");
  }
  if (n > std::numeric_limits<int>::max() / 2 ||
      ranges.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("walk too large");
  }
  std::sort(ranges.begin(), ranges.end());
  std::vector<std::pair<int, int>> a;
  for (auto [l, r] : ranges) {
    if (l <= 0 || r < l) {
      throw std::invalid_argument("invalid jump interval");
    }
    if (a.empty() || std::int64_t(a.back().second) + 1 < l) {
      a.emplace_back(l, r);
    } else {
      a.back().second = std::max(a.back().second, r);
    }
  }
  std::vector<int> dp(n), p(n + 1);
  for (int i = 0; i < n; ++i) {
    std::int64_t v = (i == 0);
    for (auto [l, r] : a) {
      if (i < l) {
        break;
      }
      v = (v + p[i - l + 1] - p[std::max(0, i - r)] + mod) % mod;
    }
    dp[i] = int(v % mod);
    p[i + 1] = int((std::int64_t(p[i]) + dp[i]) % mod);
  }
  return dp;
}
} // namespace eez::daily
