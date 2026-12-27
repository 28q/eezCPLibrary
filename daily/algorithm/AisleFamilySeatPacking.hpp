// https://28q.github.io/eezCPLibrary/daily/algorithm/AisleFamilySeatPacking.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AisleFamilySeatPacking.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t aisle_family_seat_packing(int rows, const std::vector<Cell> &reserved) {
  if (rows < 0) {
    throw std::invalid_argument("rows");
  }
  std::map<int, unsigned> mask;
  for (auto p : reserved) {
    if (p.r < 0 || p.r >= rows || p.c < 0 || p.c >= 10) {
      throw std::invalid_argument("seat");
    }
    mask[p.r] |= 1U << p.c;
  }
  std::int64_t ans = 2LL * rows;
  for (auto [r, b] : mask) {
    (void)r;
    int sides = ((b & (15U << 1)) == 0) + ((b & (15U << 5)) == 0);
    ans -= 2 - (sides ? sides : int((b & (15U << 3)) == 0));
  }
  return ans;
}
} // namespace eez::daily::board
