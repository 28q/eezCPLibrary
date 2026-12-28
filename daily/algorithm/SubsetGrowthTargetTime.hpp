// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetGrowthTargetTime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetGrowthTargetTime.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct GrowthTargetTime {
  std::int64_t time, start;
  int rate;
};
inline std::optional<GrowthTargetTime> subset_growth_target_time(const std::vector<int> &a,
                                                                 std::int64_t target) {
  using I = std::int64_t;
  if (a.size() > 200) {
    throw std::length_error("quartic DP permits at most 200 items");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("nonnegative resources required");
    }
  }
  I sum = std::accumulate(a.begin(), a.end(), I(0));
  if (target < sum) {
    throw std::invalid_argument("target must be at least the initial total");
  }
  int n = int(a.size());
  std::optional<GrowthTargetTime> out;
  for (int k = 1; k <= n; ++k) {
    std::vector<std::vector<I>> dp(k + 1, std::vector<I>(k, -1));
    dp[0][0] = 0;
    int seen = 0;
    for (int x : a) {
      ++seen;
      for (int j = std::min(k, seen); j >= 1; --j) {
        for (int r = 0; r < k; ++r) {
          if (dp[j - 1][r] >= 0) {
            auto &next = dp[j][(std::int64_t(r) + x) % k];
            next = std::max(next, dp[j - 1][r] + x);
          }
        }
      }
    }
    I start = dp[k][target % k];
    if (start >= 0 && (!out || (target - start) / k < out->time)) {
      out = GrowthTargetTime{(target - start) / k, start, k};
    }
  }
  return out;
}
} // namespace eez::daily
