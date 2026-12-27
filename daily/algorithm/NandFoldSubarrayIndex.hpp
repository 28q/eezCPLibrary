// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NandFoldSubarrayIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NandFoldSubarrayIndex.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class NandFoldSubarrayIndex {
  using I = std::int64_t;
  struct Node {
    std::array<int, 2> f{0, 1};
    std::array<I, 2> prefix{}, suffix{};
    I count = 0;
  };
  struct Merge {
    Node operator()(const Node &a, const Node &b) const {
      Node c;
      c.suffix = b.suffix;
      c.count = a.count + b.count;
      for (int x = 0; x < 2; ++x) {
        c.f[x] = b.f[a.f[x]];
        c.prefix[x] = a.prefix[x] + b.prefix[a.f[x]];
        c.suffix[b.f[x]] += a.suffix[x];
        c.count += a.suffix[x] * b.prefix[x];
      }
      return c;
    }
  };
  SegmentTree<Node, Merge> tree_;
  static Node leaf(int bit) {
    if (bit != 0 && bit != 1) {
      throw std::invalid_argument("not a bit");
    }
    Node s;
    s.f = {1, 1 - bit};
    s.prefix = {1, 1 - bit};
    s.suffix[bit] = 1;
    s.count = bit;
    return s;
  }
  static std::vector<Node> build(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    std::vector<Node> out;
    out.reserve(a.size());
    for (int b : a) {
      out.push_back(leaf(b));
    }
    return out;
  }

public:
  explicit NandFoldSubarrayIndex(const std::vector<int> &a) : tree_(build(a), Node{}, Merge{}) {}
  void set(int i, int b) { tree_.set(i, leaf(b)); }
  I count(int l, int r) const { return tree_.fold(l, r).count; }
  I total() const { return tree_.all_fold().count; }
};
} // namespace eez::daily
