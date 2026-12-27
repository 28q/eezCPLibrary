// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightwardHigherMeetingIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RightwardHigherMeetingIndex.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RightwardHigherMeetingIndex {
  struct Max {
    int operator()(int x, int y) const { return std::max(x, y); }
  };
  SegmentTree<int, Max> tree_;
  static auto valid(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    return a;
  }

public:
  explicit RightwardHigherMeetingIndex(const std::vector<int> &a)
      : tree_(valid(a), std::numeric_limits<int>::min(), Max{}) {}
  void set(int i, int h) { tree_.set(i, h); }
  int meet(int i, int j) const {
    if (j < i) {
      std::swap(i, j);
    }
    int a = tree_.get(i), b = tree_.get(j);
    if (i == j || a < b) {
      return j;
    }
    auto pos = tree_.max_right(j + 1, [&](int m) { return m <= a; });
    return pos == tree_.size() ? -1 : int(pos);
  }
};
} // namespace eez::daily
