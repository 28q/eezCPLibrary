// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointCrossProduct.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointCrossProduct.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int disjoint_cross_product(const Bits &a) {
  auto [h, w] = detail::bits(a);
  if (h > 60 || w > 60) {
    throw std::length_error("side");
  }
  struct X {
    int r, c, k;
  };
  std::vector<X> xs;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (a[i][j] == '1') {
        int k = 0;
        while (k <= i && k < h - i && k <= j && k < w - j && a[i - k][j] == '1' &&
               a[i + k][j] == '1' && a[i][j - k] == '1' && a[i][j + k] == '1') {
          xs.push_back({i, j, k});
          ++k;
        }
      }
    }
  }
  int best = 0;
  for (std::size_t i = 0; i < xs.size(); ++i) {
    for (std::size_t j = 0; j < i; ++j) {
      auto p = xs[i], q = xs[j];
      int y = std::abs(p.r - q.r), x = std::abs(p.c - q.c);
      if ((y == 0 && x <= p.k + q.k) || (x == 0 && y <= p.k + q.k) || (y <= p.k && x <= q.k) ||
          (x <= p.k && y <= q.k)) {
        continue;
      }
      best = std::max(best, (4 * p.k + 1) * (4 * q.k + 1));
    }
  }
  return best;
}
} // namespace eez::daily::board
