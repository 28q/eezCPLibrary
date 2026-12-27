// https://28q.github.io/eezCPLibrary/daily/algorithm/AxisCornerTriangleCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AxisCornerTriangleCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t axis_corner_triangle_count(const Bits &a) {
  auto [h, w] = detail::bits(a);
  std::vector<int> R(h), C(w);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '1') {
        ++R[r];
        ++C[c];
      }
    }
  }
  std::int64_t ans = 0;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '1') {
        ans += std::int64_t(R[r] - 1) * (C[c] - 1);
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
