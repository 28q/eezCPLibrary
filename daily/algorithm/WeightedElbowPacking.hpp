// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedElbowPacking.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedElbowPacking.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t weighted_elbow_packing(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (n > 25) {
    throw std::length_error("25 cells");
  }
  using U = std::uint32_t;
  using L = std::int64_t;
  struct Piece {
    U bits;
    L score;
  };
  std::vector<std::vector<Piece>> shapes(n);
  for (int i = 0; i < n; ++i) {
    for (int k = 0; k < 4; ++k) {
      int z = (k + 1) % 4, r = i / w, c = i % w, x = r + detail::dr[k], y = c + detail::dc[k],
          p = r + detail::dr[z], q = c + detail::dc[z];
      if (x >= 0 && x < h && y >= 0 && y < w && p >= 0 && p < h && q >= 0 && q < w) {
        shapes[i].push_back({(U(1) << i) | (U(1) << (x * w + y)) | (U(1) << (p * w + q)),
                             2 * L(a[r][c]) + a[x][y] + a[p][q]});
      }
    }
  }
  auto search = [&](auto &&self, int i, U used) -> L {
    if (i == n) {
      return 0;
    }
    L best = self(self, i + 1, used);
    for (auto s : shapes[i]) {
      if (!(s.bits & used) && s.score > 0) {
        best = std::max(best, s.score + self(self, i + 1, used | s.bits));
      }
    }
    return best;
  };
  return search(search, 0, 0);
}
} // namespace eez::daily::board
