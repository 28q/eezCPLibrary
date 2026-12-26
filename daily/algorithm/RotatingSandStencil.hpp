// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingSandStencil.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingSandStencil.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct StencilSand {
  std::vector<std::vector<std::int64_t>> sand;
  std::int64_t lost = 0;
};
inline StencilSand rotating_sand_stencil(const Matrix &a) {
  auto [n, w] = detail::shape(a);
  if (n < 1 || n != w || !(n & 1)) {
    throw std::invalid_argument("odd square");
  }
  StencilSand out;
  for (const auto &row : a) {
    for (int v : row) {
      if (v < 0) {
        throw std::invalid_argument("negative sand");
      }
    }
    out.sand.emplace_back(row.begin(), row.end());
  }
  int r = n / 2, c = n / 2, left = n * n - 1;
  for (int steps = 1, d = 3; left; ++steps) {
    for (int z = 0; z < 2 && left; ++z) {
      for (int k = 0; k < steps && left; ++k) {
        --left;
        int y = detail::dr[d], x = detail::dc[d];
        r += y;
        c += x;
        auto v = out.sand[r][c];
        out.sand[r][c] = 0;
        auto remain = v;
        auto put = [&](int f, int s, std::int64_t qty) {
          int a = r + f * y + s * x, b = c + f * x - s * y;
          if (a < 0 || a >= n || b < 0 || b >= n) {
            out.lost += qty;
          } else {
            out.sand[a][b] += qty;
          }
        };
        auto portion = [&](int f, int s, int pct) {
          auto qty = (v / 100) * pct + (v % 100) * pct / 100;
          remain -= qty;
          put(f, s, qty);
        };
        for (int side : {-1, 1}) {
          portion(-1, side, 1);
          portion(0, side, 7);
          portion(0, 2 * side, 2);
          portion(1, side, 10);
        }
        portion(2, 0, 5);
        put(1, 0, remain);
      }
      d = (d + 3) % 4;
    }
  }
  return out;
}
} // namespace eez::daily::board
