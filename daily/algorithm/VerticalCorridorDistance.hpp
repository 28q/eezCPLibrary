// https://28q.github.io/eezCPLibrary/daily/algorithm/VerticalCorridorDistance.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VerticalCorridorDistance.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class VerticalCorridorDistance {
  using I = std::int64_t;
  struct Node {
    int l = 0, r = 0;
    I cost = 0;
    bool fixed = false, empty = true;
  };
  std::vector<std::pair<int, int>> bounds;
  int base = 1;
  std::vector<Node> seg;
  static Node open(int l, int r) { return {l, r, 0, false, false}; }
  static I gap(int x, int y) { return x > y ? I(x) - y : I(y) - x; }
  static Node join(Node a, Node b) {
    if (a.empty) {
      return b;
    }
    if (b.empty) {
      return a;
    }
    if (a.fixed && b.fixed) {
      return {a.l, b.r, a.cost + b.cost + gap(a.r, b.l), true, false};
    }
    if (a.fixed) {
      int end = std::clamp(a.r, b.l, b.r);
      return {a.l, end, a.cost + gap(a.r, end), true, false};
    }
    if (b.fixed) {
      int start = std::clamp(b.l, a.l, a.r);
      return {start, b.r, b.cost + gap(b.l, start), true, false};
    }
    int lo = std::max(a.l, b.l), hi = std::min(a.r, b.r);
    if (lo <= hi) {
      return open(lo, hi);
    }
    int x = a.r < b.l ? a.r : a.l, y = a.r < b.l ? b.l : b.r;
    return {x, y, gap(x, y), true, false};
  }

public:
  explicit VerticalCorridorDistance(std::vector<std::pair<int, int>> a) : bounds(std::move(a)) {
    if (bounds.size() > (1u << 26)) {
      throw std::length_error("corridor size");
    }
    int n = int(bounds.size());
    while (base < n) {
      base *= 2;
    }
    seg.resize(2 * base);
    for (int i = 0; i < n; ++i) {
      auto [l, r] = bounds[i];
      if (l > r || (i && (l > bounds[i - 1].second || r < bounds[i - 1].first))) {
        throw std::invalid_argument("disjoint corridor");
      }
      seg[base + i] = open(l, r);
    }
    for (int i = base - 1; i > 0; --i) {
      seg[i] = join(seg[2 * i], seg[2 * i + 1]);
    }
  }
  I distance(int l, int y, int r, int z) const {
    for (auto [i, v] : {std::pair{l, y}, std::pair{r, z}}) {
      if (i < 0 || i >= int(bounds.size()) || v < bounds[i].first || v > bounds[i].second) {
        throw std::invalid_argument("endpoint");
      }
    }
    if (l > r) {
      std::swap(l, r);
      std::swap(y, z);
    }
    I dx = r - l;
    Node A = open(y, y), B = open(z, z);
    for (l += base, r += base + 1; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        A = join(A, seg[l++]);
      }
      if (r & 1) {
        B = join(seg[--r], B);
      }
    }
    return dx + join(A, B).cost;
  }
};
} // namespace eez::daily::board
