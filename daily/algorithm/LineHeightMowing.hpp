// https://28q.github.io/eezCPLibrary/daily/algorithm/LineHeightMowing.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineHeightMowing.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::pair<std::vector<int>, std::vector<int>>>
line_height_mowing(const Matrix &a, int initial) {
  auto [h, w] = detail::shape(a);
  std::vector<int> r(h, INT32_MIN), c(w, INT32_MIN);
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (a[i][j] > initial) {
        return {};
      }
      r[i] = std::max(r[i], a[i][j]);
      c[j] = std::max(c[j], a[i][j]);
    }
  }
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (std::min(r[i], c[j]) != a[i][j]) {
        return {};
      }
    }
  }
  if (!w) {
    std::fill(r.begin(), r.end(), initial);
  }
  return std::pair{r, c};
}
} // namespace eez::daily::board
