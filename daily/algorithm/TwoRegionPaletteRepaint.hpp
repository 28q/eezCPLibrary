// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRegionPaletteRepaint.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRegionPaletteRepaint.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TwoRegionPalette {
  int edits, inside, outside;
};
inline Bits letter_y_stencil(int n) {
  if (n < 1 || n % 2 == 0) {
    throw std::invalid_argument("odd size");
  }
  if (std::int64_t(n) * n > INT32_MAX - 1) {
    throw std::length_error("stencil size");
  }
  Bits b(n, std::string(n, '0'));
  for (int r = 0; r < n; ++r) {
    if (r <= n / 2) {
      b[r][r] = b[r][n - 1 - r] = '1';
    } else {
      b[r][n / 2] = '1';
    }
  }
  return b;
}
inline TwoRegionPalette two_region_palette_repaint(const Matrix &a, const Bits &mask) {
  auto [h, w] = detail::shape(a);
  if (detail::bits(mask) != detail::Shape{h, w}) {
    throw std::invalid_argument("mask size");
  }
  int counts[2][3]{};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] < 0 || a[r][c] > 2) {
        throw std::invalid_argument("color");
      }
      ++counts[mask[r][c] - '0'][a[r][c]];
    }
  }
  TwoRegionPalette v{INT32_MAX, 0, 1};
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      if (i != j) {
        int n = h * w - counts[1][i] - counts[0][j];
        if (n < v.edits) {
          v = {n, i, j};
        }
      }
    }
  }
  return v;
}
} // namespace eez::daily::board
