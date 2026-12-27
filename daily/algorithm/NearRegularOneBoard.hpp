// https://28q.github.io/eezCPLibrary/daily/algorithm/NearRegularOneBoard.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearRegularOneBoard.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<int, Bits> near_regular_one_board(int n, std::int64_t k) {
  if (n <= 0 || k < 0 || k > std::int64_t(n) * n) {
    throw std::invalid_argument("board cardinality");
  }
  Bits a(n, std::string(n, '0'));
  for (std::int64_t j = 0; j < k; ++j) {
    auto r = j % n, c = (r + j / n) % n;
    a[r][c] = '1';
  }
  return {k % n ? 2 : 0, std::move(a)};
}
} // namespace eez::daily::board
