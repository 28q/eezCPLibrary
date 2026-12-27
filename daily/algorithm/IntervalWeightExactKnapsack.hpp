// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWeightExactKnapsack.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWeightExactKnapsack.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t>
interval_weight_exact_knapsack(const std::vector<std::array<int, 3>> &a, int weight) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (weight < 0) {
    throw std::invalid_argument("negative target");
  }
  if (weight > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("weight too large");
  }
  using I = std::int64_t;
  constexpr I neg = std::numeric_limits<I>::min();
  std::vector<I> dp(weight + 1, neg);
  dp[0] = 0;
  for (auto [l, r, v] : a) {
    if (l < 0 || r < l) {
      throw std::invalid_argument("weight limits");
    }
    auto next = dp;
    std::deque<int> q;
    for (int w = 0; w <= weight; ++w) {
      while (!q.empty() && q.front() < w - r) {
        q.pop_front();
      }
      if (w >= l && dp[w - l] != neg) {
        while (!q.empty() && dp[q.back()] <= dp[w - l]) {
          q.pop_back();
        }
        q.push_back(w - l);
      }
      if (!q.empty()) {
        next[w] = std::max(next[w], dp[q.front()] + v);
      }
    }
    dp.swap(next);
  }
  if (dp[weight] == neg) {
    return std::nullopt;
  }
  return dp[weight];
}
} // namespace eez::daily
