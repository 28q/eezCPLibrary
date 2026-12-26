// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedStepMinimumSpan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedStepMinimumSpan.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int signed_step_minimum_span(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int dmax = 0;
  for (int d : a) {
    if (d < 0) {
      throw std::invalid_argument("negative step");
    }
    dmax = std::max(dmax, d);
  }
  if (dmax > 200000) {
    throw std::length_error("step too large");
  }
  int bound = 2 * dmax, inf = bound + 1;
  std::vector<int> dp(bound + 1, inf), next(dp);
  dp[0] = 0;
  for (int d : a) {
    std::fill(next.begin(), next.end(), inf);
    for (int i = 0; i <= bound; ++i) {
      if (dp[i] != inf) {
        if (i + d <= bound) {
          next[i + d] = std::min(next[i + d], std::max(dp[i], i + d));
        }
        int j = std::max(0, i - d);
        next[j] = std::min(next[j], dp[i] + std::max(0, d - i));
      }
    }
    dp.swap(next);
  }
  return *std::min_element(dp.begin(), dp.end());
}
} // namespace eez::daily
