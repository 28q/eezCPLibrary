// https://28q.github.io/eezCPLibrary/daily/algorithm/DiamondSymmetryPadding.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiamondSymmetryPadding.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DiamondPadding {
  int added;
  Cell center;
};
inline DiamondPadding diamond_symmetry_padding(const Matrix &rows) {
  int n = rows.size();
  if (n < 1 || n > 999 || !(n % 2)) {
    throw std::invalid_argument("diamond rows");
  }
  int k = (n + 1) / 2, m = k - 1;
  auto exists = [&](int y, int x) {
    return y >= 0 && x >= 0 && y < n && x < n && std::abs(y - m) + std::abs(x - m) <= m &&
           ((x + y - m) % 2 == 0);
  };
  Matrix a(n, std::vector<int>(n));
  for (int r = 0; r < n; ++r) {
    int len = k - std::abs(r - m), off = std::abs(r - m);
    if (int(rows[r].size()) != len) {
      throw std::invalid_argument("row width");
    }
    for (int j = 0; j < len; ++j) {
      a[r][off + 2 * j] = rows[r][j];
    }
  }
  auto choose = [&](bool vertical) {
    int best = -1;
    for (int v = 0; v < n; ++v) {
      if (best >= 0 && std::abs(v - m) >= std::abs(best - m)) {
        continue;
      }
      bool ok = true;
      for (int r = 0; r < n && ok; ++r) {
        for (int c = std::abs(r - m); c < n - std::abs(r - m); c += 2) {
          int y = vertical ? r : 2 * v - r, x = vertical ? 2 * v - c : c;
          if (exists(y, x) && a[y][x] != a[r][c]) {
            ok = false;
            break;
          }
        }
      }
      if (ok) {
        best = v;
      }
    }
    return best;
  };
  Cell center{choose(false), choose(true)};
  int d = k + std::abs(center.r - m) + std::abs(center.c - m);
  return {d * d - k * k, center};
}
} // namespace eez::daily::board
