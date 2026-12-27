// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfSubtractArrayBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HalfSubtractArrayBudget.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t half_subtract_array_budget(const std::vector<int> &a, int k, int halves,
                                               int subs) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0 || halves < 0 || subs < 0) {
    throw std::invalid_argument("negative parameter");
  }
  int n = int(a.size()), H = std::min(n, halves), S = std::min(n, subs);
  using I = std::int64_t;
  std::vector<std::vector<I>> dp(H + 1, std::vector<I>(S + 1));
  I total = 0;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative element");
    }
    total += x;
    int removed = x / 2, both = -1;
    if (x >= k) {
      both = k + (x - k) / 2;
      if (x - removed >= k) {
        both = std::max(both, removed + k);
      }
    }
    for (int i = H; i >= 0; --i) {
      for (int j = S; j >= 0; --j) {
        I z = dp[i][j];
        if (i) {
          z = std::max(z, dp[i - 1][j] + removed);
        }
        if (j && x >= k) {
          z = std::max(z, dp[i][j - 1] + k);
        }
        if (i && j && both >= 0) {
          z = std::max(z, dp[i - 1][j - 1] + both);
        }
        dp[i][j] = z;
      }
    }
  }
  return total - dp[H][S];
}
} // namespace eez::daily
