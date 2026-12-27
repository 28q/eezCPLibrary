// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedOutwardSeatAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedOutwardSeatAssignment.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t weighted_outward_seat_assignment(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  for (int w : a) {
    if (w < 0) {
      throw std::invalid_argument("negative weight");
    }
  }
  std::vector<int> v(n);
  std::iota(v.begin(), v.end(), 0);
  std::sort(v.begin(), v.end(), [&](int i, int j) { return a[i] > a[j]; });
  std::vector<I> dp(n + 1);
  auto extend = [](I z, I extra) {
    if (z > std::numeric_limits<I>::max() - extra) {
      throw std::overflow_error("assignment score");
    }
    return z + extra;
  };
  for (int k = 0; k < n; ++k) {
    int i = v[k];
    std::vector<I> nd(k + 2);
    for (int l = 0; l <= k; ++l) {
      int r = n - 1 - (k - l);
      nd[l] = std::max(nd[l], extend(dp[l], I(a[i]) * std::abs(i - r)));
      nd[l + 1] = std::max(nd[l + 1], extend(dp[l], I(a[i]) * std::abs(i - l)));
    }
    dp.swap(nd);
  }
  return *std::max_element(dp.begin(), dp.end());
}
} // namespace eez::daily
