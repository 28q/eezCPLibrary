#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBlockingCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBlockingCost.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BlockingCostPlan {
  std::int64_t limit;
  std::vector<int> removed;
};
inline BlockingCostPlan balanced_blocking_cost(const std::vector<int> &a,
                                               const std::vector<int> &fee) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != fee.size()) {
    throw std::invalid_argument("different lengths");
  }
  int n = static_cast<int>(a.size());
  std::vector<std::int64_t> prefix(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0 || fee[i] < 0) {
      throw std::invalid_argument("negative weight or fee");
    }
    prefix[i + 1] = prefix[i] + a[i];
  }
  auto solve = [&](std::int64_t x, std::vector<int> *parent) {
    std::deque<std::pair<int, std::int64_t>> q{{-1, 0}};
    std::int64_t cost = 0;
    for (int i = 0; i <= n; ++i) {
      while (prefix[i] - prefix[q.front().first + 1] > x) {
        q.pop_front();
      }
      if (parent) {
        (*parent)[i] = q.front().first;
      }
      cost = q.front().second + (i < n ? fee[i] : 0);
      while (!q.empty() && q.back().second >= cost) {
        q.pop_back();
      }
      q.emplace_back(i, cost);
    }
    return cost <= x;
  };
  std::int64_t lo = 0, hi = prefix.back();
  while (lo < hi) {
    auto mid = lo + (hi - lo) / 2;
    if (solve(mid, nullptr)) {
      hi = mid;
    } else {
      lo = mid + 1;
    }
  }
  std::vector<int> par(n + 1);
  solve(lo, &par);
  std::vector<int> out;
  for (int p = par[n]; p >= 0; p = par[p]) {
    out.push_back(p);
  }
  std::reverse(out.begin(), out.end());
  return {lo, out};
}
} // namespace eez::daily
