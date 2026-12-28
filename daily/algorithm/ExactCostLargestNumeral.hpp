// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactCostLargestNumeral.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCostLargestNumeral.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {
inline std::optional<std::string> exact_cost_largest_numeral(const std::array<int, 9> &cost,
                                                             int budget) {
  if (budget < 0 || budget >= std::numeric_limits<int>::max() / 2) {
    throw std::invalid_argument("invalid budget");
  }
  for (int x : cost) {
    if (x < 0) {
      throw std::invalid_argument("cost must be positive or zero for unavailable");
    }
  }
  std::vector<int> dp(budget + 1, -1);
  dp[0] = 0;
  for (int j = 1; j <= budget; ++j) {
    for (int c : cost) {
      if (c && j >= c && dp[j - c] >= 0) {
        dp[j] = std::max(dp[j], 1 + dp[j - c]);
      }
    }
  }
  if (dp[budget] <= 0) {
    return std::nullopt;
  }
  std::string digits;
  for (int left = budget; left;) {
    for (int i = 8; i >= 0; --i) {
      int c = cost[i];
      if (c && left >= c && dp[left - c] == dp[left] - 1) {
        digits.push_back(char('1' + i));
        left -= c;
        break;
      }
    }
  }
  return digits;
}
} // namespace eez::daily
