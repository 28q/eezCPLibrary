// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryRowValueFlipPlan.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryRowValueFlipPlan.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct BinaryRowValuePlan {
  std::vector<bool> rows, cols;
  std::vector<int> ones;
  std::optional<std::uint64_t> score64;
};
inline BinaryRowValuePlan binary_row_value_flip_plan(const Bits &b) {
  auto [h, w] = detail::bits(b);
  BinaryRowValuePlan z{std::vector<bool>(h), std::vector<bool>(w), std::vector<int>(w), 0};
  if (!w) {
    return z;
  }
  for (int i = 0; i < h; ++i) {
    z.rows[i] = b[i][0] == '0';
    for (int j = 0; j < w; ++j) {
      z.ones[j] += ((b[i][j] == '1') != z.rows[i]);
    }
  }
  for (int j = 0; j < w; ++j) {
    if (z.ones[j] < h - z.ones[j]) {
      z.cols[j] = true;
      z.ones[j] = h - z.ones[j];
    }
    auto x = std::uint64_t(z.ones[j]);
    if (z.score64) {
      if (*z.score64 > (std::numeric_limits<std::uint64_t>::max() - x) / 2) {
        z.score64.reset();
      } else {
        *z.score64 = 2 * (*z.score64) + x;
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
