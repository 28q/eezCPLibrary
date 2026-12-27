// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightCircuitEight.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightCircuitEight.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::array<Cell, 64> knight_circuit_eight(Cell s) {
  if (s.r < 0 || s.r > 7 || s.c < 0 || s.c > 7) {
    throw std::invalid_argument("start");
  }
  constexpr std::array<int, 64> cycle{
      0,  17, 32, 49, 59, 53, 63, 46, 61, 55, 38, 23, 6,  12, 2,  8,  25, 40, 57, 51, 34, 24,
      9,  3,  13, 7,  22, 5,  15, 30, 47, 62, 45, 39, 54, 60, 50, 56, 41, 58, 48, 42, 52, 35,
      18, 28, 43, 33, 16, 1,  11, 26, 36, 19, 29, 44, 27, 37, 31, 21, 4,  14, 20, 10};
  static_assert([](auto p) {
    unsigned long long used = 0;
    for (int i = 0; i < 64; ++i) {
      int u = p[i], v = p[(i + 1) % 64];
      if (u < 0 || u >= 64 || used >> u & 1ULL) {
        return false;
      }
      used |= 1ULL << u;
      int a = u / 8 - v / 8, b = u % 8 - v % 8;
      if (a * a + b * b != 5) {
        return false;
      }
    }
    return true;
  }(cycle));
  int offset =
      static_cast<int>(std::find(cycle.begin(), cycle.end(), s.r * 8 + s.c) - cycle.begin());
  std::array<Cell, 64> out{};
  for (int i = 0; i < 64; ++i) {
    int v = cycle[(i + offset) % 64];
    out[i] = {v / 8, v % 8};
  }
  return out;
}
} // namespace eez::daily::board
