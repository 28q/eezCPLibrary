// https://28q.github.io/eezCPLibrary/daily/algorithm/NumberedCheckerRectangleSum.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NumberedCheckerRectangleSum.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t numbered_checker_rectangle_sum(std::uint64_t width, std::uint64_t top,
                                                    std::uint64_t left, std::uint64_t bottom,
                                                    std::uint64_t right, std::uint32_t mod) {
  if (!mod || top > bottom || left > right || right > width) {
    throw std::invalid_argument("query");
  }
  using U = std::uint64_t;
  auto stats = [&](U l, U r, U parity) -> std::pair<U, U> {
    if (l == r) {
      return {0, 0};
    }
    U first = l + ((l & 1) != parity);
    if (first >= r) {
      return {0, 0};
    }
    U diff = r - first, n = diff / 2 + (diff % 2), z = n % mod;
    return {z, z * ((first % mod + (n - 1) % mod) % mod) % mod};
  };
  U result = 0;
  for (U p = 0; p < 2; ++p) {
    auto [n, rs] = stats(top, bottom, p);
    auto [m, cs] = stats(left, right, p);
    U x = (rs * (width % mod) % mod) * m % mod;
    U y = n * ((cs + m) % mod) % mod;
    result = (result + x + y) % mod;
  }
  return result;
}
} // namespace eez::daily::board
