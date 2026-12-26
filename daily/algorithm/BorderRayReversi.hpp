// https://28q.github.io/eezCPLibrary/daily/algorithm/BorderRayReversi.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BorderRayReversi.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class BorderRayReversi {
  int n;
  std::size_t s = 1;
  std::vector<int> col, row;
  std::int64_t count;
  int query(const std::vector<int> &t, int i) const {
    int v = n - 1;
    for (std::size_t k = s + i; k; k /= 2) {
      v = std::min(v, t[k]);
    }
    return v;
  }
  void cap(std::vector<int> &t, int lo, int hi, int val) {
    for (std::size_t l = s + lo, r = s + hi; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        t[l] = std::min(t[l], val);
        ++l;
      }
      if (r & 1) {
        --r;
        t[r] = std::min(t[r], val);
      }
    }
  }
  std::int64_t apply(std::vector<int> &a, std::vector<int> &b, int x) {
    if (x < 1 || x >= n - 1) {
      throw std::out_of_range("interior line");
    }
    int stop = query(a, x);
    count -= stop - 1;
    cap(a, x, x + 1, 1);
    cap(b, 1, stop, x);
    return count;
  }

public:
  explicit BorderRayReversi(int side) : n(side), count(0) {
    if (n < 3 || n > 10000000) {
      throw std::invalid_argument("side");
    }
    while (s < std::size_t(n)) {
      s *= 2;
    }
    col.assign(2 * s, n - 1);
    row = col;
    count = std::int64_t(n - 2) * (n - 2);
  }
  std::int64_t down(int c) { return apply(col, row, c); }
  std::int64_t right(int r) { return apply(row, col, r); }
  std::int64_t remaining() const { return count; }
};
} // namespace eez::daily::board
