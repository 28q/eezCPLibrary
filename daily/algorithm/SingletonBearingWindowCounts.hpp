// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingletonBearingWindowCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingletonBearingWindowCounts.hpp.html
#pragma once
#include "../data-structure/IntervalCoverage.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> singleton_bearing_window_counts(const std::vector<int> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<int> bounds(n + 1), out;
  std::iota(bounds.begin(), bounds.end(), 0);
  IntervalCoverage<int> active(std::move(bounds));
  std::map<int, std::pair<int, int>> last;
  for (int i = 0; i < n; ++i) {
    auto &z = last.try_emplace(a[i], -1, -1).first->second;
    auto [p, q] = z;
    if (p >= 0) {
      active.erase_one(q + 1, p + 1);
    }
    active.insert(p + 1, i + 1);
    z = {i, p};
    out.push_back(int(active.union_length()));
  }
  return out;
}
} // namespace eez::daily
