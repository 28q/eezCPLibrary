// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatedPatchOccurrences.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatedPatchOccurrences.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
inline std::array<std::vector<Cell>, 4> rotated_patch_occurrences(const Bits &a, Bits p) {
  auto [h, w] = detail::shape(a);
  auto [u, v] = detail::shape(p);
  if (!u || !v) {
    throw std::invalid_argument("patch");
  }
  std::array<std::vector<Cell>, 4> z;
  for (int t = 0; t < 4; ++t) {
    for (int r = 0; r <= h - u; ++r) {
      for (int c = 0; c <= w - v; ++c) {
        int k = 0;
        while (k < u && a[r + k].compare(c, v, p[k]) == 0) {
          ++k;
        }
        if (k == u) {
          z[t].push_back({r, c});
        }
      }
    }
    if (t < 3) {
      Bits b(v, std::string(u, ' '));
      for (int i = 0; i < u; ++i) {
        for (int j = 0; j < v; ++j) {
          b[j][u - 1 - i] = p[i][j];
        }
      }
      p = std::move(b);
      std::swap(u, v);
    }
  }
  return z;
}
} // namespace eez::daily::board
