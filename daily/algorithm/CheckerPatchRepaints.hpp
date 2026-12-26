// https://28q.github.io/eezCPLibrary/daily/algorithm/CheckerPatchRepaints.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheckerPatchRepaints.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CheckerPatch {
  int edits;
  Cell upper_left;
  char first_color;
};
inline CheckerPatch checker_patch_repaints(const Bits &g, int height, int width) {
  auto [h, w] = detail::bits(g);
  if (height <= 0 || height > h || width <= 0 || width > w) {
    throw std::invalid_argument("patch");
  }
  std::vector<std::vector<int>> sums(h + 1, std::vector<int>(w + 1));
  for (int i = 0; i < h; ++i) {
    int row = 0;
    for (int j = 0; j < w; ++j) {
      row += (g[i][j] - '0') != ((i ^ j) & 1);
      sums[i + 1][j + 1] = sums[i][j + 1] + row;
    }
  }
  CheckerPatch best{std::numeric_limits<int>::max(), {0, 0}, '0'};
  int area = height * width;
  for (int i = 0; i <= h - height; ++i) {
    for (int j = 0; j <= w - width; ++j) {
      int u = i + height, v = j + width;
      int wrong = (sums[u][v] - sums[i][v]) - (sums[u][j] - sums[i][j]);
      int count = std::min(wrong, area - wrong);
      if (count < best.edits) {
        best = {count, {i, j}, static_cast<char>('0' + (((i ^ j) & 1) ^ (wrong > area - wrong)))};
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
