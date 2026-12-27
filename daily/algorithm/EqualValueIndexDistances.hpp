// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualValueIndexDistances.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualValueIndexDistances.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> equal_value_index_distances(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<I> d(n);
  std::map<int, std::pair<I, I>> counts;
  for (int i = 0; i < n; ++i) {
    auto &[c, s] = counts[a[i]];
    d[i] = c * i - s;
    ++c;
    s += i;
  }
  counts.clear();
  for (int i = n - 1; i >= 0; --i) {
    auto &[c, s] = counts[a[i]];
    d[i] += s - c * i;
    ++c;
    s += i;
  }
  return d;
}
} // namespace eez::daily
