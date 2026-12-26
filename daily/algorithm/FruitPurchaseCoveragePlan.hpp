// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FruitPurchaseCoveragePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FruitPurchaseCoveragePlan.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FruitCoveragePurchases {
  std::int64_t cost = 0;
  std::vector<int> paid;
};
inline FruitCoveragePurchases fruit_purchase_coverage_plan(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  std::vector<std::int64_t> cost(n + 1);
  std::vector<int> next(n);
  std::deque<int> q;
  for (int i = n - 1; i >= 0; --i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative price");
    }
    int last = std::min(n, 2 * i + 2);
    while (!q.empty() && q.front() > last) {
      q.pop_front();
    }
    while (!q.empty() && cost[q.back()] >= cost[i + 1]) {
      q.pop_back();
    }
    q.push_back(i + 1);
    next[i] = q.front();
    cost[i] = a[i] + cost[next[i]];
  }
  FruitCoveragePurchases out;
  out.cost = cost[0];
  for (int i = 0; i < n; i = next[i]) {
    out.paid.push_back(i);
  }
  return out;
}
} // namespace eez::daily
