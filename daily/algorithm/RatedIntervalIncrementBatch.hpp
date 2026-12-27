// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatedIntervalIncrementBatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RatedIntervalIncrementBatch.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t>
rated_interval_increment_batch(const std::vector<int> &a,
                               const std::vector<std::pair<int, int>> &rounds) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (rounds.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many rounds");
  }
  for (auto [l, r] : rounds) {
    if (l > r) {
      throw std::invalid_argument("reversed interval");
    }
  }
  if (a.empty()) {
    return {};
  }
  using I = std::int64_t;
  int n = (int)a.size();
  std::vector<int> order(n);
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });
  I base = a[order[0]];
  std::vector<I> d(n);
  for (int i = 1; i < n; ++i) {
    d[i] = I(a[order[i]]) - a[order[i - 1]];
  }
  FenwickTree<I> f(std::move(d));
  for (auto [l, r] : rounds) {
    auto lo = f.lower_bound(I(l) - base), hi = f.lower_bound(I(r) + 1 - base);
    if (lo < hi) {
      f.add(lo, 1);
      if (hi < a.size()) {
        f.add(hi, -1);
      }
    }
  }
  std::vector<I> out(n);
  for (int i = 0; i < n; ++i) {
    out[order[i]] = base + f.prefix_sum(i + 1);
  }
  return out;
}
} // namespace eez::daily
