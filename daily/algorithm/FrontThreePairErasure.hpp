#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrontThreePairErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FrontThreePairErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t front_three_pair_erasure(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  if (!n) {
    return 0;
  }
  int base = 1 + (n - 1) / 2 * 2;
  std::vector<std::int64_t> dp(n), next(n);
  for (int j = 0; j < base; ++j) {
    dp[j] = base < n ? std::max(a[j], a[base]) : a[j];
  }
  for (int i = base - 2; i >= 1; i -= 2) {
    for (int j = 0; j < i; ++j) {
      next[j] = std::min({dp[j] + std::max(a[i], a[i + 1]), dp[i] + std::max(a[j], a[i + 1]),
                          dp[i + 1] + std::max(a[j], a[i])});
    }
    dp.swap(next);
  }
  return dp[0];
}
} // namespace eez::daily
