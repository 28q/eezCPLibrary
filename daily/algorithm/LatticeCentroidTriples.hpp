// https://28q.github.io/eezCPLibrary/daily/algorithm/LatticeCentroidTriples.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatticeCentroidTriples.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t lattice_centroid_triples(const std::vector<Cell> &p) {
  if (p.size() > 1000000) {
    throw std::length_error("point count");
  }
  std::int64_t c[9] = {}, ans = 0;
  auto rem = [](int x) { return (x % 3 + 3) % 3; };
  for (auto q : p) {
    ++c[rem(q.r) * 3 + rem(q.c)];
  }
  for (int i = 0; i < 9; ++i) {
    for (int j = i; j < 9; ++j) {
      for (int k = j; k < 9; ++k) {
        if ((i / 3 + j / 3 + k / 3) % 3 == 0 && (i % 3 + j % 3 + k % 3) % 3 == 0) {
          if (i == k) {
            ans += c[i] * (c[i] - 1) * (c[i] - 2) / 6;
          } else if (i == j) {
            ans += c[i] * (c[i] - 1) / 2 * c[k];
          } else if (j == k) {
            ans += c[j] * (c[j] - 1) / 2 * c[i];
          } else {
            ans += c[i] * c[j] * c[k];
          }
        }
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
