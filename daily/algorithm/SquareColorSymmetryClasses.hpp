// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareColorSymmetryClasses.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareColorSymmetryClasses.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SquareColorClasses {
  std::uint32_t rotations, dihedral;
};
inline SquareColorClasses square_color_symmetry_classes(std::uint64_t n, std::uint32_t colors) {
  constexpr std::uint64_t p = 1000000007;
  if (!n || n > 1000000000) {
    throw std::invalid_argument("size");
  }
  auto pow = [&](std::uint64_t e) {
    std::uint64_t a = colors % p, x = 1;
    while (e) {
      if (e & 1) {
        x = x * a % p;
      }
      a = a * a % p;
      e >>= 1;
    }
    return x;
  };
  auto S = n * n, odd = n & 1;
  auto rot = (pow(S) + pow((S + odd) / 2) + 2 * pow((S + 3 * odd) / 4)) % p;
  auto refl = (2 * pow((S + n) / 2) + 2 * pow((S + odd * n) / 2)) % p;
  return {static_cast<std::uint32_t>(rot * 250000002 % p),
          static_cast<std::uint32_t>((rot + refl) * 125000001 % p)};
}
} // namespace eez::daily::board
