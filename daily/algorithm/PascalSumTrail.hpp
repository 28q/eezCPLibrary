// https://28q.github.io/eezCPLibrary/daily/algorithm/PascalSumTrail.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PascalSumTrail.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> pascal_sum_trail(int n) {
  if (n < 1 || n > 1000000000) {
    throw std::invalid_argument("Pascal target");
  }
  std::vector<Cell> p;
  if (n <= 30) {
    for (int r = 0; r < n; ++r) {
      p.push_back({r, 0});
    }
    return p;
  }
  unsigned mask = static_cast<unsigned>(n - 30);
  bool left = true;
  for (int r = 0; r < 30; ++r) {
    if ((mask >> r) & 1U) {
      for (int t = 0; t <= r; ++t) {
        p.push_back({r, left ? t : r - t});
      }
      left = !left;
    } else {
      p.push_back({r, left ? 0 : r});
    }
  }
  for (int r = 30; r < 30 + std::popcount(mask); ++r) {
    p.push_back({r, left ? 0 : r});
  }
  return p;
}
} // namespace eez::daily::board
