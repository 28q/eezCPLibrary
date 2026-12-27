// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleRankSubsequenceCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleRankSubsequenceCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> divisible_rank_subsequence_counts(const std::vector<int> &a, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("invalid modulus");
  }
  int n = (int)a.size();
  std::vector<int> dp(n + 1), low;
  dp[0] = 1 % mod;
  auto take = [&](int k) {
    dp[k] = static_cast<int>((static_cast<std::int64_t>(dp[k]) + dp[k - 1]) % mod);
  };
  for (int i = 0; i < n; ++i) {
    int v = a[i], limit = i + 1;
    if (v <= 0) {
      throw std::invalid_argument("positive entries required");
    }
    if (static_cast<std::int64_t>(limit) * limit <= v) {
      for (int k = limit; k > 0; --k) {
        if (v % k == 0) {
          take(k);
        }
      }
    } else {
      low.clear();
      for (int d = 1; d <= v / d; ++d) {
        if (v % d == 0) {
          int hi = v / d;
          if (hi <= limit && hi != d) {
            take(hi);
          }
          low.push_back(d);
        }
      }
      for (auto it = low.rbegin(); it != low.rend(); ++it) {
        take(*it);
      }
    }
  }
  return dp;
}
} // namespace eez::daily
