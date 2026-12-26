// https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRowColumnSummands.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonnegativeRowColumnSummands.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::pair<std::vector<int>, std::vector<int>>>
nonnegative_row_column_summands(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty board");
  }
  std::vector<int> rows(h), cols(w);
  for (int r = 0; r < h; ++r) {
    rows[r] = *std::min_element(a[r].begin(), a[r].end());
    if (rows[r] < 0) {
      throw std::invalid_argument("negative");
    }
  }
  for (int c = 0; c < w; ++c) {
    cols[c] = a[0][c] - rows[0];
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (std::int64_t(rows[r]) + cols[c] != a[r][c]) {
        return std::nullopt;
      }
    }
  }
  return std::pair{std::move(rows), std::move(cols)};
}
} // namespace eez::daily::board
