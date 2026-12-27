// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlmostIncreasingRangeIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlmostIncreasingRangeIndex.hpp.html
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class AlmostIncreasingRangeIndex {
  std::vector<int> a_;
  FenwickTree<int> tree_;
  static std::vector<int> flags(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    std::vector<int> f(a.size());
    for (int i = 1; i + 1 < (int)a.size(); ++i) {
      f[i] = a[i - 1] >= a[i] && a[i] >= a[i + 1];
    }
    return f;
  }
  int flag(int i) const { return a_[i - 1] >= a_[i] && a_[i] >= a_[i + 1]; }

public:
  explicit AlmostIncreasingRangeIndex(const std::vector<int> &a) : a_(a), tree_(flags(a)) {}
  void set(int i, int x) {
    int n = (int)a_.size();
    if (i < 0 || i >= n) {
      throw std::out_of_range("invalid index");
    }
    int lo = std::max(1, i - 1), hi = std::min(n - 2, i + 1);
    for (int j = lo; j <= hi; ++j) {
      tree_.add(j, -flag(j));
    }
    a_[i] = x;
    for (int j = lo; j <= hi; ++j) {
      tree_.add(j, flag(j));
    }
  }
  int length(int l, int r) const {
    if (l < 0 || r < l || r > (int)a_.size()) {
      throw std::out_of_range("invalid range");
    }
    if (r - l <= 2) {
      return r - l;
    }
    return r - l - tree_.sum(l + 1, r - 1);
  }
};
} // namespace eez::daily
