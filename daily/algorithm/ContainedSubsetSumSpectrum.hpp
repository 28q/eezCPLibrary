// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedSubsetSumSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedSubsetSumSpectrum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> contained_subset_sum_spectrum(const std::vector<int> &a, int limit,
                                                      int mod = 998244353) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  if (limit < 0) {
    throw std::invalid_argument("negative bound");
  }
  if (limit > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("limit too large");
  }
  std::vector<int> dp(limit + 1), out(dp);
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative weight");
    }
    dp[0] = int((std::int64_t(dp[0]) + 1) % mod);
    for (int j = limit; j >= x; --j) {
      dp[j] = int((std::int64_t(dp[j]) + dp[j - x]) % mod);
    }
    for (int j = 0; j <= limit; ++j) {
      out[j] = int((std::int64_t(out[j]) + dp[j]) % mod);
    }
  }
  return out;
}
} // namespace eez::daily
