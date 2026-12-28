// https://28q.github.io/eezCPLibrary/daily/algorithm/AppleGardenBoundary.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppleGardenBoundary.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct AppleGardenBoundary {
  std::uint64_t radius, perimeter;
};
inline AppleGardenBoundary apple_garden_boundary(std::uint64_t a) {
  using U = std::uint64_t;
  if (!a) {
    return {0, 0};
  }
  auto enough = [&](U r) {
    U v = 2 * r * (r + 1), w = 2 * r + 1;
    return v >= a / w + (a % w != 0);
  };
  U lo = 0, hi = 1;
  while (!enough(hi)) {
    hi *= 2;
  }
  while (lo + 1 < hi) {
    auto m = (lo + hi) / 2;
    if (enough(m)) {
      hi = m;
    } else {
      lo = m;
    }
  }
  return {hi, 8 * hi};
}
} // namespace eez::daily::board
