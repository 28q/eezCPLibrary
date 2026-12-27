// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SiteStrideHopCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SiteStrideHopCounts.hpp.html
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> site_stride_hop_counts(const std::vector<int> &a, int mod = 998244353) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  int n = (int)a.size(), b = int(std::sqrt(static_cast<double>(n)));
  std::vector<std::vector<int>> sum(b + 1);
  for (int s = 1; s <= b; ++s) {
    sum[s].resize(s);
  }
  std::vector<int> dp(n);
  for (int i = n - 1; i >= 0; --i) {
    int s = a[i];
    if (s <= 0) {
      throw std::invalid_argument("nonpositive stride");
    }
    std::int64_t v = 1;
    if (s <= b) {
      v += sum[s][i % s];
    } else {
      for (std::int64_t j = std::int64_t(i) + s; j < n; j += s) {
        v += dp[static_cast<std::size_t>(j)];
      }
    }
    dp[i] = int(v % mod);
    for (int q = 1; q <= b; ++q) {
      int &z = sum[q][i % q];
      z = int((std::int64_t(z) + dp[i]) % mod);
    }
  }
  return dp;
}
} // namespace eez::daily
