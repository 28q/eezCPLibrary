// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerBoundedLabeledBipartitions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LowerBoundedLabeledBipartitions.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int lower_bounded_labeled_bipartitions(const std::vector<int> &a, int left, int right) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (left < 0 || right < 0) {
    throw std::invalid_argument("negative threshold");
  }
  std::int64_t total = 0;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative entry");
    }
    total += x;
  }
  if (total < std::int64_t(left) + right) {
    return 0;
  }
  const int size = std::max(left, right), M = 1000000007;
  std::vector<int> dp(size);
  if (size) {
    dp[0] = 1;
  }
  int all = 1;
  for (int x : a) {
    all = all * 2 % M;
    for (int j = size - 1; j >= x; --j) {
      dp[j] += dp[j - x];
      if (dp[j] >= M) {
        dp[j] -= M;
      }
    }
  }
  for (int i = 0; i < size; ++i) {
    if (i < left) {
      all -= dp[i];
      if (all < 0) {
        all += M;
      }
    }
    if (i < right) {
      all -= dp[i];
      if (all < 0) {
        all += M;
      }
    }
  }
  return all;
}
} // namespace eez::daily
