// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMagicPatch.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestMagicPatch.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MagicPatch {
  int side;
  Cell upper_left;
  std::int64_t sum;
};
inline MagicPatch largest_magic_patch(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h == 0 || w == 0) {
    return {0, {0, 0}, 0};
  }
  using V = std::vector<std::vector<std::int64_t>>;
  V rows(h + 1, std::vector<std::int64_t>(w + 1)), cols = rows, diag = rows, anti = rows;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      auto x = a[r][c];
      rows[r][c + 1] = rows[r][c] + x;
      cols[r + 1][c] = cols[r][c] + x;
      diag[r + 1][c + 1] = diag[r][c] + x;
      anti[r + 1][c] = anti[r][c + 1] + x;
    }
  }
  std::vector<int> rr(h * w), cc(h * w);
  for (int k = std::min(h, w); k > 0; --k) {
    auto row = [&](int r, int c) { return rows[r][c + k] - rows[r][c]; };
    auto col = [&](int r, int c) { return cols[r + k][c] - cols[r][c]; };
    for (int r = h - 1; r >= 0; --r) {
      for (int c = w - k; c >= 0; --c) {
        rr[r * w + c] = (r + 1 < h && row(r, c) == row(r + 1, c)) ? rr[(r + 1) * w + c] + 1 : 1;
      }
    }
    for (int r = h - k; r >= 0; --r) {
      for (int c = w - 1; c >= 0; --c) {
        cc[r * w + c] = (c + 1 < w && col(r, c) == col(r, c + 1)) ? cc[r * w + c + 1] + 1 : 1;
      }
    }
    for (int r = 0; r <= h - k; ++r) {
      for (int c = 0; c <= w - k; ++c) {
        auto s = row(r, c);
        if (rr[r * w + c] >= k && cc[r * w + c] >= k && s == col(r, c) &&
            s == diag[r + k][c + k] - diag[r][c] && s == anti[r + k][c] - anti[r][c + k]) {
          return {k, {r, c}, s};
        }
      }
    }
  }
  throw std::logic_error("one cell is magic");
}
} // namespace eez::daily::board
