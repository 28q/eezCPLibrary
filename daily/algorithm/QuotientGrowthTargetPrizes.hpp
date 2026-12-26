// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotientGrowthTargetPrizes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuotientGrowthTargetPrizes.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct QuotientGrowthRewards {
  std::int64_t reward = 0;
  std::vector<int> point_cost;
};
inline QuotientGrowthRewards quotient_growth_target_prizes(const std::vector<int> &a,
                                                           const std::vector<int> &prize,
                                                           int budget) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != prize.size() || budget < 0) {
    throw std::invalid_argument("length or budget");
  }
  int b = 1;
  for (int x : a) {
    if (x < 1 || x > 100000) {
      throw std::invalid_argument("goal outside supported range");
    }
    b = std::max(b, x);
  }
  std::vector<int> dist(b + 1, b + 1);
  dist[1] = 0;
  for (int v = 1; v < b; ++v) {
    for (int x = 1; x <= v;) {
      int g = v / x;
      if (v + g <= b) {
        dist[v + g] = std::min(dist[v + g], dist[v] + 1);
      }
      x = v / g + 1;
    }
  }
  QuotientGrowthRewards out;
  std::int64_t useful = 0;
  for (int x : a) {
    out.point_cost.push_back(dist[x]);
    useful += dist[x];
  }
  int k = static_cast<int>(std::min<std::int64_t>(budget, useful));
  std::vector<std::int64_t> dp(static_cast<std::size_t>(k) + 1);
  for (int i = 0; i < (int)a.size(); ++i) {
    if (prize[i] < 0) {
      throw std::invalid_argument("negative prize");
    }
    int w = out.point_cost[i];
    for (int j = k; j >= w; --j) {
      dp[j] = std::max(dp[j], dp[j - w] + prize[i]);
    }
  }
  out.reward = dp[k];
  return out;
}
} // namespace eez::daily
