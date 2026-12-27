// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRayQueenPathCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRayQueenPathCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t three_ray_queen_path_count(const Bits &a, std::uint32_t mod) {
  auto [h, w] = detail::bits(a);
  if (!mod) {
    throw std::invalid_argument("modulus");
  }
  using U = std::uint32_t;
  using L = std::uint64_t;
  std::vector<U> col(w), diag(w);
  U ways = 0;
  for (int r = 0; r < h; ++r) {
    U row = 0, prev = 0;
    for (int c = 0; c < w; ++c) {
      U next = diag[c];
      if (a[r][c] == '1') {
        ways = row = col[c] = diag[c] = 0;
      } else {
        ways = !r && !c ? 1 % mod : (L(row) + col[c] + prev) % mod;
        row = (L(row) + ways) % mod;
        col[c] = (L(col[c]) + ways) % mod;
        diag[c] = (L(prev) + ways) % mod;
      }
      prev = next;
    }
  }
  return ways;
}
} // namespace eez::daily::board
