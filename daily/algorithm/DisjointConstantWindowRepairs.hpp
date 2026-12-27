// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointConstantWindowRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointConstantWindowRepairs.hpp.html
#pragma once
#include "../data-structure/DynamicWeightedQuantile.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ConstantWindowRepairPlan {
  std::int64_t cost;
  std::vector<std::pair<int, int>> start_value;
};
inline std::optional<ConstantWindowRepairPlan>
disjoint_constant_window_repairs(const std::vector<int> &a, int width, int k) {
  using I = std::int64_t;
  if (width <= 0 || k < 0) {
    throw std::invalid_argument("invalid width or count");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k > n / width) {
    return std::nullopt;
  }
  if (!k) {
    return ConstantWindowRepairPlan{0, {}};
  }
  std::vector<I> cost(n - width + 1);
  std::vector<int> val(cost.size());
  DynamicWeightedQuantile window;
  for (int i = 0; i < n; ++i) {
    window.add_weight(a[i]);
    if (i >= width) {
      window.erase_weight(a[i - width]);
    }
    if (i >= width - 1) {
      int s = i - width + 1;
      cost[s] = I(window.minimum_cost().lo);
      val[s] = int(window.median_interval()->first);
    }
  }
  constexpr I inf = std::numeric_limits<I>::max();
  std::vector<I> dp(n + 1);
  std::vector<std::vector<bool>> take(k, std::vector<bool>(n + 1));
  for (int j = 0; j < k; ++j) {
    std::vector<I> next(n + 1, inf);
    for (int i = 1; i <= n; ++i) {
      next[i] = next[i - 1];
      if (i >= width && dp[i - width] != inf && dp[i - width] + cost[i - width] < next[i]) {
        next[i] = dp[i - width] + cost[i - width];
        take[j][i] = true;
      }
    }
    dp.swap(next);
  }
  ConstantWindowRepairPlan out{dp[n], {}};
  for (int i = n, j = k - 1; j >= 0;) {
    if (take[j][i]) {
      i -= width;
      out.start_value.emplace_back(i, val[i]);
      --j;
    } else {
      --i;
    }
  }
  std::reverse(out.start_value.begin(), out.start_value.end());
  return out;
}
} // namespace eez::daily
