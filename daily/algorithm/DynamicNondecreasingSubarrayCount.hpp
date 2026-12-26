// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicNondecreasingSubarrayCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicNondecreasingSubarrayCount.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class DynamicNondecreasingSubarrayCount {
  struct Node {
    int n = 0, prefix = 0, suffix = 0, l = 0, r = 0;
    std::int64_t count = 0;
  };
  struct Merge {
    Node operator()(const Node &a, const Node &b) const {
      if (!a.n) {
        return b;
      }
      if (!b.n) {
        return a;
      }
      bool join = a.r <= b.l;
      return {a.n + b.n,
              a.prefix + (a.prefix == a.n && join ? b.prefix : 0),
              b.suffix + (b.suffix == b.n && join ? a.suffix : 0),
              a.l,
              b.r,
              a.count + b.count + (join ? static_cast<std::int64_t>(a.suffix) * b.prefix : 0)};
    }
  };
  static Node point(int v) { return {1, 1, 1, v, v, 1}; }
  static std::vector<Node> nodes(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    std::vector<Node> v;
    v.reserve(a.size());
    for (int x : a) {
      v.push_back(point(x));
    }
    return v;
  }
  SegmentTree<Node, Merge> tree_;

public:
  explicit DynamicNondecreasingSubarrayCount(const std::vector<int> &a)
      : tree_(nodes(a), Node{}, Merge{}) {}
  void set(int i, int x) {
    if (i < 0) {
      throw std::out_of_range("negative index");
    }
    tree_.set(i, point(x));
  }
  std::int64_t count(int l, int r) const {
    if (l < 0 || r < l) {
      throw std::out_of_range("invalid range");
    }
    return tree_.fold(l, r).count;
  }
};
} // namespace eez::daily
