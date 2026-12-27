// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalMedianLattice.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalMedianLattice.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MedianLattice {
  std::int64_t first2, last2, step2, count;
};
inline MedianLattice interval_median_lattice(const std::vector<std::pair<int, int>> &a) {
  if (a.empty()) {
    throw std::invalid_argument("empty median");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many intervals");
  }
  std::vector<int> l, r;
  for (auto [u, v] : a) {
    if (u > v) {
      throw std::invalid_argument("reversed bounds");
    }
    l.push_back(u);
    r.push_back(v);
  }
  std::sort(l.begin(), l.end());
  std::sort(r.begin(), r.end());
  auto i = (a.size() - 1) / 2, j = a.size() / 2;
  std::int64_t x = std::int64_t(l[i]) + l[j], y = std::int64_t(r[i]) + r[j], step = i == j ? 2 : 1;
  return {x, y, step, (y - x) / step + 1};
}
} // namespace eez::daily
