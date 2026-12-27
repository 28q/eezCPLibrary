// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionBudgetPartitionCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionBudgetPartitionCounts.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> inversion_budget_partition_counts(const std::vector<int> &a,
                                                          std::int64_t limit) {
  using I = std::int64_t;
  constexpr int mod = 1000000007;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (limit < 0) {
    throw std::invalid_argument("negative inversion limit");
  }
  int n = int(a.size());
  auto keys = a;
  std::sort(keys.begin(), keys.end());
  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
  std::vector<int> rank;
  for (int v : a) {
    rank.push_back(int(std::lower_bound(keys.begin(), keys.end(), v) - keys.begin()));
  }
  FenwickTree<int> fw(keys.size());
  std::vector<int> dp(n + 1), pref(n + 2);
  dp[0] = 1;
  pref[1] = 1;
  int l = 0;
  I inv = 0;
  for (int r = 0; r < n; ++r) {
    inv += r - l - fw.prefix_sum(rank[r] + 1);
    fw.add(rank[r], 1);
    while (inv > limit) {
      int x = rank[l++];
      fw.add(x, -1);
      inv -= fw.prefix_sum(x);
    }
    int z = pref[r + 1] - pref[l];
    if (z < 0) {
      z += mod;
    }
    dp[r + 1] = z;
    pref[r + 2] = int((I(pref[r + 1]) + z) % mod);
  }
  return dp;
}
} // namespace eez::daily
