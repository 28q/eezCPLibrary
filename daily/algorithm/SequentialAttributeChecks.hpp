// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SequentialAttributeChecks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SequentialAttributeChecks.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int sequential_attribute_checks(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int total = int(std::count(a.begin(), a.end(), 0)), z = 0;
  std::vector<int> dp(total + 1), diff(total + 2);
  auto flush = [&]() {
    int gain = 0;
    for (int j = 0; j <= z; ++j) {
      gain += diff[j];
      diff[j] = 0;
      dp[j] += gain;
    }
    diff[z + 1] = 0;
  };
  for (int x : a) {
    if (x == 0) {
      flush();
      dp[z + 1] = dp[z];
      for (int j = z; j > 0; --j) {
        dp[j] = std::max(dp[j], dp[j - 1]);
      }
      ++z;
    } else if (x > 0 && x <= z) {
      ++diff[x];
      --diff[z + 1];
    } else if (x < 0 && x >= -z) {
      ++diff[0];
      --diff[z + x + 1];
    }
  }
  flush();
  return *std::max_element(dp.begin(), dp.end());
}
} // namespace eez::daily
