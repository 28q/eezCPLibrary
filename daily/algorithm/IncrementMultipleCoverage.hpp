// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementMultipleCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMultipleCoverage.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t>
increment_multiple_coverage(const std::vector<std::uint64_t> &a,
                            const std::vector<std::uint64_t> &targets) {
  using U = std::uint64_t;
  constexpr U bound = 1000000000000000000ULL;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2) || targets.size() > 8) {
    throw std::length_error("at most 8 targets");
  }
  std::vector<U> t;
  for (U x : targets) {
    if (!x) {
      throw std::invalid_argument("zero divisor");
    }
    if (std::find(t.begin(), t.end(), x) == t.end()) {
      t.push_back(x);
    }
  }
  int s = 1 << t.size();
  std::vector<U> lcm(s, 1);
  for (int mask = 1; mask < s; ++mask) {
    int b = int(std::countr_zero(unsigned(mask)));
    U v = lcm[mask & (mask - 1)], z = t[b] / std::gcd(v, t[b]);
    if (z > bound / v) {
      throw std::length_error("combined lcm exceeds 1e18");
    }
    lcm[mask] = v * z;
  }
  if (s == 1) {
    return 0;
  }
  if (a.empty()) {
    return std::nullopt;
  }
  std::vector<U> dp(s, bound + 1);
  dp[0] = 0;
  for (U x : a) {
    auto next = dp;
    std::vector<U> cost(s);
    for (int m = 1; m < s; ++m) {
      cost[m] = (lcm[m] - (x % lcm[m])) % lcm[m];
    }
    for (int m = 0; m < s; ++m) {
      int left = (s - 1) ^ m;
      if (dp[m] > bound) {
        continue;
      }
      for (int u = left; u; u = (u - 1) & left) {
        next[m | u] = std::min(next[m | u], dp[m] + cost[u]);
      }
    }
    dp.swap(next);
  }
  return dp.back();
}
} // namespace eez::daily
