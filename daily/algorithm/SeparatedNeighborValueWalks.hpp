// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedNeighborValueWalks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedNeighborValueWalks.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> separated_neighbor_value_walks(int length, int values, int gap,
                                                       int mod = 998244353) {
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  if (length <= 0 || values < 0 || gap < 0) {
    throw std::invalid_argument("invalid dimensions");
  }
  if (values > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many values");
  }
  if (!values) {
    return {};
  }
  using I = std::int64_t;
  std::vector<int> dp(values, 1 % mod), p(values + 1);
  for (int k = 1; k < length; ++k) {
    for (int i = 0; i < values; ++i) {
      p[i + 1] = int((I(p[i]) + dp[i]) % mod);
    }
    for (int i = 0; i < values; ++i) {
      I x = p[values];
      if (gap) {
        int lo = int(std::max<I>(0, I(i) - gap + 1)), hi = int(std::min<I>(values, I(i) + gap));
        x += I(p[lo]) - p[hi];
      }
      dp[i] = int((x + mod) % mod);
    }
  }
  return dp;
}
} // namespace eez::daily
