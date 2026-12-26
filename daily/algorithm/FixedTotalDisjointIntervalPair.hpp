// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedTotalDisjointIntervalPair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedTotalDisjointIntervalPair.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct LengthPricedInterval {
  int l, r, cost;
};
struct TotalLengthPair {
  std::int64_t cost;
  int first, second;
};
inline std::optional<TotalLengthPair>
fixed_total_disjoint_interval_pair(const std::vector<LengthPricedInterval> &a,
                                   std::int64_t length) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  std::vector<int> order(n), ends(n);
  for (auto s : a) {
    if (s.l >= s.r) {
      throw std::invalid_argument("nonpositive length");
    }
  }
  if (length <= 0) {
    return std::nullopt;
  }
  std::iota(order.begin(), order.end(), 0);
  ends = order;
  std::sort(order.begin(), order.end(), [&](int x, int y) { return a[x].l < a[y].l; });
  std::sort(ends.begin(), ends.end(), [&](int x, int y) { return a[x].r < a[y].r; });
  auto dur = [&](int i) { return static_cast<I>(a[i].r) - a[i].l; };
  std::map<I, std::pair<int, int>> best;
  int j = 0;
  std::optional<TotalLengthPair> sol;
  for (int i : order) {
    while (j < n && a[ends[j]].r <= a[i].l) {
      int z = ends[j++];
      auto [it, fresh] = best.try_emplace(dur(z), a[z].cost, z);
      if (!fresh && a[z].cost < it->second.first) {
        it->second = {a[z].cost, z};
      }
    }
    auto it = best.find(length - dur(i));
    if (it != best.end()) {
      I x = static_cast<I>(it->second.first) + a[i].cost;
      if (!sol || x < sol->cost) {
        sol = TotalLengthPair{x, it->second.second, i};
      }
    }
  }
  return sol;
}
} // namespace eez::daily
