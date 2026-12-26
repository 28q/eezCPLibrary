#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DuplicatePenaltyPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DuplicatePenaltyPartition.hpp.html
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DuplicatePartitionPlan {
  std::int64_t cost;
  std::vector<int> ends;
};
inline DuplicatePartitionPlan duplicate_penalty_partition(const std::vector<int> &a, int base) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (base < 0) {
    throw std::invalid_argument("negative base fee");
  }
  using L = std::int64_t;
  using E = std::pair<L, int>;
  int n = (int)a.size();
  if (!n) {
    return {0, {}};
  }
  constexpr L inf = std::numeric_limits<L>::max();
  auto op = [](E x, E y) { return std::min(x, y); };
  auto inc = [](int w, E x) {
    if (x.first != std::numeric_limits<L>::max()) {
      x.first += w;
    }
    return x;
  };
  auto plus = [](int x, int y) { return x + y; };
  auto seg = make_lazy_segment_tree<int>(std::vector<E>(n, {inf, 0}), E{inf, 0}, op, inc, plus);
  std::map<int, std::pair<int, int>> ends;
  std::vector<int> par(n + 1);
  L prev = 0;
  for (int i = 0; i < n; ++i) {
    seg.set(i, {prev + base, i});
    auto [it, fresh] = ends.try_emplace(a[i], -1, -1);
    (void)fresh;
    auto [q, p] = it->second;
    if (q >= 0) {
      seg.apply(0, q + 1, 1);
    }
    if (p >= 0) {
      seg.apply(q + 1, p + 1, 2);
    }
    auto [val, l] = seg.all_fold();
    prev = val;
    par[i + 1] = l;
    it->second = {p, i};
  }
  std::vector<int> out;
  for (int i = n; i; i = par[i]) {
    out.push_back(i);
  }
  std::reverse(out.begin(), out.end());
  return {prev, out};
}
} // namespace eez::daily
