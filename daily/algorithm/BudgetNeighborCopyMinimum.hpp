#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetNeighborCopyMinimum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetNeighborCopyMinimum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t budget_neighbor_copy_minimum(const std::vector<int> &a, int k) {
  if (k < 0) {
    throw std::invalid_argument("negative copy budget");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many points");
  }
  const int n = static_cast<int>(a.size());
  if (!n) {
    return 0;
  }
  if (k >= n - 1) {
    return std::int64_t(n) * (*std::min_element(a.begin(), a.end()));
  }
  // Row i stores the cheapest prefix [0,i) at each available budget.
  const int ring = k + 2;
  std::vector<std::vector<std::int64_t>> dp(ring, std::vector<std::int64_t>(k + 1));
  for (int i = 1; i <= n; ++i) {
    auto &row = dp[i % ring];
    std::fill(row.begin(), row.end(), std::numeric_limits<std::int64_t>::max());
    int mn = a[i - 1];
    for (int used = 0; used <= k && used < i; ++used) {
      mn = std::min(mn, a[i - 1 - used]);
      const auto amount = std::int64_t(used + 1) * mn;
      const auto &before = dp[(i - 1 - used) % ring];
      for (int b = used; b <= k; ++b) {
        row[b] = std::min(row[b], before[b - used] + amount);
      }
    }
  }
  return dp[n % ring][k];
}
} // namespace eez::daily
