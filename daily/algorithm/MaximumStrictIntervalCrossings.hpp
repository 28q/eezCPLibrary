// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictIntervalCrossings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictIntervalCrossings.hpp.html
#pragma once
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct StrictCrossingInterval {
  int count, l, r;
};
inline StrictCrossingInterval
maximum_strict_interval_crossings(int bound, const std::vector<std::pair<int, int>> &a) {
  if (bound < 1) {
    throw std::invalid_argument("empty interval domain");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 8)) {
    throw std::length_error("too many segments");
  }
  using I = std::int64_t;
  using P = std::pair<int, int>;
  std::vector<I> xs{0, 1, bound};
  for (auto [l, r] : a) {
    if (l < 0 || l >= r || r > bound) {
      throw std::invalid_argument("invalid interval");
    }
    for (int z : {l, r}) {
      xs.push_back(z);
      if (z < bound) {
        xs.push_back(I(z) + 1);
      }
    }
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  int m = int(xs.size());
  std::vector<std::vector<std::array<int, 3>>> event(m + 1);
  auto id = [&](I x) { return int(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin()); };
  auto rect = [&](I la, I lb, I ra, I rb) {
    int l = id(la), r = id(lb), p = id(ra), q = id(rb);
    if (l < r && p < q) {
      event[l].push_back({p, q, 1});
      event[r].push_back({p, q, -1});
    }
  };
  for (auto [l, r] : a) {
    rect(0, l, I(l) + 1, r);
    rect(I(l) + 1, r, I(r) + 1, I(bound) + 1);
  }
  std::vector<P> v;
  for (int j = 0; j < m; ++j) {
    v.push_back({0, -j});
  }
  auto op = [](P a, P b) { return std::max(a, b); };
  auto map = [](int z, P p) {
    p.first += z;
    return p;
  };
  auto compose = [](int f, int g) { return f + g; };
  auto tree = make_lazy_segment_tree<int>(std::move(v), P{-1, 0}, op, map, compose);
  StrictCrossingInterval best{0, 0, 1};
  for (int i = 0; i + 1 < m; ++i) {
    for (auto [l, r, x] : event[i]) {
      tree.apply(l, r, x);
    }
    auto [k, rg] = tree.fold(i + 1, m);
    if (k > best.count) {
      best = {k, int(xs[i]), int(xs[-rg])};
    }
  }
  return best;
}
} // namespace eez::daily
