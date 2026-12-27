// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMatrixRankIndex.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMatrixRankIndex.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct OrderedMatrixRank {
  int value;
  std::int64_t below, at_most;
};
class OrderedMatrixRankIndex {
  Matrix a;
  int h, w;
  std::int64_t count(std::int64_t x) const {
    int c = w;
    std::int64_t n = 0;
    for (int r = 0; r < h; ++r) {
      while (c && a[r][c - 1] > x) {
        --c;
      }
      n += c;
    }
    return n;
  }

public:
  explicit OrderedMatrixRankIndex(Matrix v) : a(std::move(v)) {
    auto s = detail::shape(a);
    h = s.h;
    w = s.w;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if ((r && a[r - 1][c] > a[r][c]) || (c && a[r][c - 1] > a[r][c])) {
          throw std::invalid_argument("not sorted");
        }
      }
    }
  }
  OrderedMatrixRank select(std::int64_t k) const {
    if (k < 1 || k > std::int64_t(h) * w) {
      throw std::out_of_range("rank");
    }
    std::int64_t lo = a[0][0], hi = a[h - 1][w - 1];
    while (lo < hi) {
      auto m = lo + (hi - lo) / 2;
      if (count(m) >= k) {
        hi = m;
      } else {
        lo = m + 1;
      }
    }
    return {int(lo), count(lo - 1), count(lo)};
  }
};
} // namespace eez::daily::board
