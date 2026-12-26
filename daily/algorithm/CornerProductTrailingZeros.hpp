// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerProductTrailingZeros.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerProductTrailingZeros.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct CornerZeroRoute {
  std::int64_t zeros;
  Cell start, corner, finish;
};
inline CornerZeroRoute corner_product_trailing_zeros(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  using Count = std::array<std::int64_t, 2>;
  int n = h * w;
  std::vector<Count> hc(n), vc(n), ex(n);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int v = r * w + c;
      auto x = a[r][c];
      if (x <= 0) {
        throw std::invalid_argument("nonpositive");
      }
      for (int k = 0; k < 2; ++k) {
        int p = k ? 5 : 2;
        while (x % p == 0) {
          x /= p;
          ++ex[v][k];
        }
        hc[v][k] = ex[v][k] + (c ? hc[v - 1][k] : 0);
        vc[v][k] = ex[v][k] + (r ? vc[v - w][k] : 0);
      }
    }
  }
  CornerZeroRoute best{-1, {}, {}, {}};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      for (int side = 0; side < 2; ++side) {
        for (int down = 0; down < 2; ++down) {
          Count count{};
          int v = r * w + c;
          for (int k = 0; k < 2; ++k) {
            auto hor = side ? hc[r * w + w - 1][k] - hc[v][k] + ex[v][k] : hc[v][k];
            auto vert = down ? vc[(h - 1) * w + c][k] - vc[v][k] + ex[v][k] : vc[v][k];
            count[k] = hor + vert - ex[v][k];
          }
          auto z = std::min(count[0], count[1]);
          if (z > best.zeros) {
            best = {z, {r, side ? w - 1 : 0}, {r, c}, {down ? h - 1 : 0, c}};
          }
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
