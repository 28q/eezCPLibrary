// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerlessBalancedBlade.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerlessBalancedBlade.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<std::pair<int, Cell>> cornerless_balanced_blade(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h > 1000 || w > 1000) {
    throw std::length_error("blade dimensions");
  }
  using V = std::array<std::int64_t, 3>;
  int W = w + 1;
  std::vector<V> p((h + 1) * W);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      std::int64_t m = a[r][c];
      if (m < 0 || m > 1000000) {
        throw std::invalid_argument("mass");
      }
      V z{m, m * r, m * c};
      for (int k = 0; k < 3; ++k) {
        p[(r + 1) * W + c + 1][k] =
            z[k] + p[r * W + c + 1][k] + p[(r + 1) * W + c][k] - p[r * W + c][k];
      }
    }
  }
  for (int n = std::min(h, w); n >= 3; --n) {
    for (int r = 0; r <= h - n; ++r) {
      for (int c = 0; c <= w - n; ++c) {
        V z{};
        for (int k = 0; k < 3; ++k) {
          z[k] = p[(r + n) * W + c + n][k] - p[r * W + c + n][k] - p[(r + n) * W + c][k] +
                 p[r * W + c][k];
        }
        for (int y : {r, r + n - 1}) {
          for (int x : {c, c + n - 1}) {
            std::int64_t m = a[y][x];
            z[0] -= m;
            z[1] -= m * y;
            z[2] -= m * x;
          }
        }
        if (2 * z[1] == (2 * r + n - 1) * z[0] && 2 * z[2] == (2 * c + n - 1) * z[0]) {
          return std::pair{n, Cell{r, c}};
        }
      }
    }
  }
  return {};
}
} // namespace eez::daily::board
