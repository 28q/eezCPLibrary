#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectableIntervalSpread.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SelectableIntervalSpread.hpp.html
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct IntervalSpreadPlan {
  std::int64_t spread;
  int low, high;
  std::vector<int> selected;
};
inline IntervalSpreadPlan
selectable_interval_spread(const std::vector<int> &a,
                           const std::vector<std::pair<int, int>> &intervals) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  using E = std::pair<L, int>;
  if (intervals.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many intervals");
  }
  int n = (int)a.size();
  std::vector<std::vector<int>> start(n + 1), end(n + 1);
  for (int j = 0; j < (int)intervals.size(); ++j) {
    auto [l, r] = intervals[j];
    if (l < 0 || l >= r || r > n) {
      throw std::invalid_argument("invalid interval");
    }
    start[l].push_back(j);
    end[r].push_back(j);
  }
  if (!n) {
    return {0, -1, -1, {}};
  }
  E no{std::numeric_limits<L>::min(), -1};
  std::vector<E> leaves(n);
  for (int i = 0; i < n; ++i) {
    leaves[i] = {a[i], i};
  }
  auto op = [](E x, E y) { return std::max(x, y); };
  auto map = [](int f, E x) {
    if (x.second != -1) {
      x.first += f;
    }
    return x;
  };
  auto plus = [](int x, int y) { return x + y; };
  auto tree = make_lazy_segment_tree<int>(std::move(leaves), no, op, map, plus);
  IntervalSpreadPlan best{-1, -1, -1, {}};
  int active = 0;
  for (int i = 0; i < n; ++i) {
    for (int x : end[i]) {
      auto [l, r] = intervals[x];
      tree.apply(l, r, 1);
      --active;
    }
    for (int x : start[i]) {
      auto [l, r] = intervals[x];
      tree.apply(l, r, -1);
      ++active;
    }
    auto [hi, j] = tree.all_fold();
    L v = hi - (L(a[i]) - active);
    if (v > best.spread) {
      best = {v, i, j, {}};
    }
  }
  for (int j = 0; j < (int)intervals.size(); ++j) {
    auto [l, r] = intervals[j];
    if (l <= best.low && best.low < r) {
      best.selected.push_back(j);
    }
  }
  return best;
}
} // namespace eez::daily
