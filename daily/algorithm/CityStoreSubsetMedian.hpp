// https://28q.github.io/eezCPLibrary/daily/algorithm/CityStoreSubsetMedian.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CityStoreSubsetMedian.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::pair<std::int64_t, std::vector<int>>>
city_store_subset_median(const std::vector<Cell> &homes, const std::vector<Cell> &sites, int k) {
  using I = std::int64_t;
  int n = sites.size();
  if (sites.size() > 20 || homes.size() > 1000000 || k < 0 || k > n) {
    throw std::invalid_argument("store count");
  }
  if (!k && !homes.empty()) {
    return std::nullopt;
  }
  std::vector<int> cur, ans;
  I best = std::numeric_limits<I>::max();
  auto search = [&](auto &&self, int i, const std::vector<I> &dist) -> void {
    if (int(cur.size()) == k) {
      I total = 0;
      for (I x : dist) {
        total += x;
      }
      if (total < best) {
        best = total;
        ans = cur;
      }
      return;
    }
    for (int t = i; t <= n - (k - int(cur.size())); ++t) {
      auto d = dist;
      for (std::size_t j = 0; j < homes.size(); ++j) {
        I v = std::abs(I(homes[j].r) - sites[t].r) + std::abs(I(homes[j].c) - sites[t].c);
        d[j] = std::min(d[j], v);
      }
      cur.push_back(t);
      self(self, t + 1, d);
      cur.pop_back();
    }
  };
  search(search, 0, std::vector<I>(homes.size(), std::numeric_limits<I>::max()));
  return std::pair{best, ans};
}
} // namespace eez::daily::board
