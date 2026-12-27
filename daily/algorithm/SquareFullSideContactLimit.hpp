// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareFullSideContactLimit.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareFullSideContactLimit.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SquareFullSideContact {
  std::int64_t pairs, width, full_rows, tail;
};
inline SquareFullSideContact square_full_side_contact_limit(std::int64_t n) {
  if (n < 1 || n > 1000000000000000000LL) {
    throw std::invalid_argument("n");
  }
  std::int64_t lo = 1, hi = 1000000000;
  while (lo < hi) {
    auto m = (lo + hi) / 2;
    if (m * m >= n) {
      hi = m;
    } else {
      lo = m + 1;
    }
  }
  auto w = lo, h = n / w + (n % w != 0);
  return {2 * n - w - h, w, n / w, n % w};
}
} // namespace eez::daily::board
