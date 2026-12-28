// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicStrictExtremaCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicStrictExtremaCounts.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class DynamicStrictExtremaCounts {
  std::vector<int> a;
  FenwickTree<int> peaks, valleys;
  std::pair<int, int> flags(int i) const {
    if (i < 1 || i + 1 >= int(a.size())) {
      return {0, 0};
    }
    return {a[i] > a[i - 1] && a[i] > a[i + 1], a[i] < a[i - 1] && a[i] < a[i + 1]};
  }

public:
  explicit DynamicStrictExtremaCounts(std::vector<int> v)
      : a(std::move(v)), peaks(a.size()), valleys(a.size()) {
    if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    for (int i = 1; i + 1 < int(a.size()); ++i) {
      auto [p, q] = flags(i);
      if (p) {
        peaks.add(i, 1);
      }
      if (q) {
        valleys.add(i, 1);
      }
    }
  }
  void set(int i, int value) {
    if (i < 0 || i >= int(a.size())) {
      throw std::out_of_range("position");
    }
    a[i] = value;
    for (int j = std::max(1, i - 1); j <= i + 1 && j + 1 < int(a.size()); ++j) {
      auto [p, q] = flags(j);
      peaks.set(j, p);
      valleys.set(j, q);
    }
  }
  std::pair<int, int> query(int l, int r) const {
    if (l < 0 || r < l || r > int(a.size())) {
      throw std::out_of_range("range");
    }
    if (r - l < 3) {
      return {0, 0};
    }
    return {peaks.sum(l + 1, r - 1), valleys.sum(l + 1, r - 1)};
  }
};
} // namespace eez::daily
