#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnitDailyInventoryTrades.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnitDailyInventoryTrades.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct InventoryTradePlan {
  std::int64_t profit;
  std::vector<int> action;
};
inline InventoryTradePlan one_unit_daily_inventory_trades(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using E = std::pair<int, int>;
  std::priority_queue<E, std::vector<E>, std::greater<E>> heap;
  InventoryTradePlan ans{0, std::vector<int>(a.size())};
  for (int i = 0; i < (int)a.size(); ++i) {
    int p = a[i];
    if (p < 0) {
      throw std::invalid_argument("negative price");
    }
    if (!heap.empty() && heap.top().first < p) {
      auto [q, j] = heap.top();
      heap.pop();
      ans.profit += std::int64_t(p) - q;
      --ans.action[j];
      ++ans.action[i];
      heap.emplace(p, i);
    }
    heap.emplace(p, i);
  }
  return ans;
}
} // namespace eez::daily
