#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllIntervalsSingletonRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AllIntervalsSingletonRepairs.hpp.html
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
inline std::vector<int> all_intervals_singleton_repairs(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  const int n = static_cast<int>(a.size());
  const int inf = std::numeric_limits<int>::max();
  auto tree = make_lazy_segment_tree<int>(
      std::vector<int>(n, 0), inf, [](int u, int v) { return std::min(u, v); },
      [](int f, int x) { return x == inf ? inf : x + f; }, [](int u, int v) { return u + v; });
  std::map<int, std::pair<int, int>> last;
  std::vector<int> out;
  int start = 0;
  for (int i = 0; i < n; ++i) {
    auto &v = last.try_emplace(a[i], -1, -1).first->second;
    auto [p, q] = v;
    tree.apply(q + 1, p + 1, -1);
    tree.apply(p + 1, i + 1, 1);
    v = {i, p};
    if (tree.fold(start, i + 1) == 0) {
      out.push_back(i);
      start = i + 1;
    }
  }
  return out;
}
} // namespace eez::daily
