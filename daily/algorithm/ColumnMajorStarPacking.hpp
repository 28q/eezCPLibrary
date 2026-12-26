// https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnMajorStarPacking.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnMajorStarPacking.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<int> column_major_star_packing(const Bits &g, const std::vector<Cell> &toggles) {
  auto [h, w] = detail::bits(g);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  std::vector<int> star(h * w);
  int count = 0, inside = 0;
  for (int j = 0; j < w; ++j) {
    for (int i = 0; i < h; ++i) {
      star[j * h + i] = g[i][j] - '0';
      count += star[j * h + i];
    }
  }
  for (int p = 0; p < count; ++p) {
    inside += star[p];
  }
  std::vector<int> result;
  result.reserve(toggles.size());
  for (auto [r, c] : toggles) {
    if (r < 0 || r >= h || c < 0 || c >= w) {
      throw std::invalid_argument("cell");
    }
    int p = c * h + r, delta = star[p] ? -1 : 1;
    star[p] += delta;
    if (p < count) {
      inside += delta;
    }
    if (delta > 0) {
      inside += star[count];
      ++count;
    } else {
      --count;
      inside -= star[count];
    }
    result.push_back(count - inside);
  }
  return result;
}
} // namespace eez::daily::board
