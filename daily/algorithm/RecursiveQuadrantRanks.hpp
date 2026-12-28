// https://28q.github.io/eezCPLibrary/daily/algorithm/RecursiveQuadrantRanks.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecursiveQuadrantRanks.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class RecursiveQuadrantRanks {
  int d;

public:
  explicit RecursiveQuadrantRanks(int depth) : d(depth) {
    if (d < 0 || d > 30) {
      throw std::invalid_argument("depth");
    }
  }
  int side() const { return 1 << d; }
  std::uint64_t rank(Cell p) const {
    if (p.r < 0 || p.c < 0 || p.r >= side() || p.c >= side()) {
      throw std::out_of_range("cell");
    }
    std::uint64_t v = 0;
    for (int i = d - 1; i >= 0; --i) {
      int r = p.r >> i & 1, c = p.c >> i & 1;
      v = 4 * v + (c ? r : 3 - r);
    }
    return v;
  }
  Cell cell(std::uint64_t v) const {
    if (v >= (std::uint64_t(1) << (2 * d))) {
      throw std::out_of_range("rank");
    }
    Cell p{0, 0};
    for (int i = 0; i < d; ++i) {
      int k = v & 3;
      v >>= 2;
      p.r |= (k == 1 || k == 2) << i;
      p.c |= (k < 2) << i;
    }
    return p;
  }
};
} // namespace eez::daily::board
