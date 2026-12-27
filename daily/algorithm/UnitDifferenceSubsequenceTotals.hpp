// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitDifferenceSubsequenceTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitDifferenceSubsequenceTotals.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UnitDifferenceTotals {
  int count, sum;
};
inline UnitDifferenceTotals unit_difference_subsequence_totals(const std::vector<int> &a) {
  using I = std::int64_t;
  constexpr I mod = 1000000007;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::map<I, std::pair<I, I>> dp;
  I cnt = 0, sum = 0;
  for (I x : a) {
    I ways = 1, weight = 0;
    for (I y : {x - 1, x + 1}) {
      auto it = dp.find(y);
      if (it != dp.end()) {
        ways += it->second.first;
        weight += it->second.second;
      }
    }
    ways %= mod;
    weight = (weight + ((x % mod + mod) % mod) * ways) % mod;
    auto &z = dp[x];
    z.first = (z.first + ways) % mod;
    z.second = (z.second + weight) % mod;
    cnt = (cnt + ways) % mod;
    sum = (sum + weight) % mod;
  }
  return {int(cnt), int(sum)};
}
} // namespace eez::daily
