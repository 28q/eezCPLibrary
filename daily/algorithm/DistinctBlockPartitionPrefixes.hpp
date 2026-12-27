// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctBlockPartitionPrefixes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctBlockPartitionPrefixes.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> distinct_block_partition_prefixes(const std::vector<int> &a,
                                                          int mod = 1000000007) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  int n = int(a.size());
  std::vector<int> dp(n + 1), pref(n + 2);
  dp[0] = 1 % mod;
  pref[1] = dp[0];
  std::map<int, int> after;
  int l = 0;
  for (int i = 0; i < n; ++i) {
    auto &next = after[a[i]];
    l = std::max(l, next);
    next = i + 1;
    dp[i + 1] = int((std::int64_t(pref[i + 1]) - pref[l] + mod) % mod);
    pref[i + 2] = int((std::int64_t(pref[i + 1]) + dp[i + 1]) % mod);
  }
  return dp;
}
} // namespace eez::daily
