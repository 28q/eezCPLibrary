// https://28q.github.io/eezCPLibrary/daily/algorithm/SkylineHeightIncreases.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkylineHeightIncreases.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SkylineIncrease {
  std::int64_t total_increase;
  Matrix board;
};
inline SkylineIncrease skyline_height_increases(Matrix a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  std::vector<std::int32_t> row(h, std::numeric_limits<std::int32_t>::min()),
      col(w, std::numeric_limits<std::int32_t>::min());
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      row[i] = std::max(row[i], a[i][j]);
      col[j] = std::max(col[j], a[i][j]);
    }
  }
  std::int64_t total = 0;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      auto height = std::min(row[i], col[j]);
      total += std::int64_t(height) - a[i][j];
      a[i][j] = height;
    }
  }
  return {total, std::move(a)};
}
} // namespace eez::daily::board
