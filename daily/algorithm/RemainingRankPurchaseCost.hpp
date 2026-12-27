// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemainingRankPurchaseCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RemainingRankPurchaseCost.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t remaining_rank_purchase_cost(const std::vector<int> &base,
                                                 const std::vector<int> &surcharge,
                                                 const std::vector<int> &required) {
  using I = std::int64_t;
  if (base.size() != surcharge.size()) {
    throw std::invalid_argument("length mismatch");
  }
  if (base.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many goods");
  }
  int n = int(base.size());
  for (int i = 0; i < n; ++i) {
    if (base[i] < 0 || surcharge[i] < 0) {
      throw std::invalid_argument("negative price");
    }
  }
  std::vector<bool> need(n);
  for (int i : required) {
    if (i < 0 || i >= n) {
      throw std::out_of_range("required item");
    }
    need[i] = true;
  }
  if (required.empty()) {
    return 0;
  }
  const I inf = std::numeric_limits<I>::max();
  std::vector<I> dp(n + 1, inf);
  dp[0] = 0;
  for (int i = 0; i < n; ++i) {
    std::vector<I> v(n + 1, inf);
    int least = surcharge[i];
    for (int j = 0; j <= i; ++j) {
      least = std::min(least, surcharge[i - j]);
      if (dp[j] != inf) {
        if (!need[i]) {
          v[j] = std::min(v[j], dp[j]);
        }
        v[j + 1] = std::min(v[j + 1], dp[j] + base[i] + least);
      }
    }
    dp.swap(v);
  }
  return *std::min_element(dp.begin(), dp.end());
}
} // namespace eez::daily
