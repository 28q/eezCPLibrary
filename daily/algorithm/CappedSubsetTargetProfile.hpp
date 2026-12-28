// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSubsetTargetProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSubsetTargetProfile.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
namespace eez::daily {
inline std::vector<bool> capped_subset_target_profile(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative K");
  }
  int n = int(a.size());
  std::vector<int> f(n + 1);
  for (int v : a) {
    if (v < 0) {
      throw std::invalid_argument("negative entry");
    }
    ++f[std::min(n, v)];
  }
  std::vector<bool> dp(std::size_t(k) + 1), out(n);
  dp[0] = true;
  int rem = n - f[0];
  for (int x = 1; x <= n; ++x) {
    for (int t = 0; t <= std::min(k / x, rem); ++t) {
      if (dp[k - t * x]) {
        out[x - 1] = true;
        break;
      }
    }
    for (int q = 0; q < f[x]; ++q) {
      for (int j = k; j >= x; --j) {
        dp[j] = dp[j] || dp[j - x];
      }
    }
    rem -= f[x];
  }
  return out;
}
} // namespace eez::daily
