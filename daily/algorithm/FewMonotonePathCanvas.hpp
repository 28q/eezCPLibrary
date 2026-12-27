// https://28q.github.io/eezCPLibrary/daily/algorithm/FewMonotonePathCanvas.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewMonotonePathCanvas.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<std::string>> few_monotone_path_canvas(int h, int w, int k) {
  if (h < 1 || w < 1 || k < 0 || k > 4) {
    throw std::invalid_argument("path canvas");
  }
  if (std::int64_t(h) * w > INT32_MAX - 1) {
    throw std::length_error("canvas size");
  }
  std::vector<std::string> a(h, std::string(w, '#'));
  if (!k) {
    return a;
  }
  int g = 1, b = 1;
  if (k >= 2) {
    if (h >= 2 && w >= k) {
      g = 2;
      b = k;
    } else if (w >= 2 && h >= k) {
      g = k;
      b = 2;
    } else if (k == 4 && h == 3 && w == 3) {
      a = {"..#", "...", "#.."};
      return a;
    } else {
      return {};
    }
  }
  for (int r = 0; r < g; ++r) {
    for (int c = 0; c < b; ++c) {
      a[r][c] = '.';
    }
  }
  for (int c = b; c < w; ++c) {
    a[g - 1][c] = '.';
  }
  for (int r = g; r < h; ++r) {
    a[r][w - 1] = '.';
  }
  return a;
}
} // namespace eez::daily::board
