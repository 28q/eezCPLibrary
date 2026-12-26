// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSquareUnitEdits.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSquareUnitEdits.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct AdjacentSquareEdits {
  std::uint64_t steps;
  std::vector<std::vector<std::int64_t>> coeff;
};
inline std::optional<AdjacentSquareEdits> adjacent_square_unit_edits(const Matrix &a,
                                                                     const Matrix &b) {
  auto shape = detail::shape(a);
  auto [h, w] = shape;
  if (shape != detail::shape(b) || !h || !w) {
    throw std::invalid_argument("shape");
  }
  AdjacentSquareEdits out{
      0, std::vector<std::vector<std::int64_t>>(h - 1, std::vector<std::int64_t>(w - 1))};
  std::vector<std::int64_t> row(w);
  bool count_overflow = false;
  // For each row convolution, strip the pair of adjacent rows first;
  // strip adjacent columns next. Each intermediate is an alternating sum
  // of at most H or HW differences of int32s (cell count < INT_MAX).
  for (int i = 0; i < h; ++i) {
    std::int64_t left = 0;
    for (int j = 0; j < w; ++j) {
      row[j] = std::int64_t(b[i][j]) - a[i][j] - row[j];
      std::int64_t x = row[j] - left;
      left = x;
      if (i == h - 1 || j == w - 1) {
        if (x != 0) {
          return std::nullopt;
        }
        continue;
      }
      out.coeff[i][j] = x;
      auto mag = static_cast<std::uint64_t>(x < 0 ? -x : x);
      if (out.steps > std::numeric_limits<std::uint64_t>::max() - mag) {
        count_overflow = true;
      } else {
        out.steps += mag;
      }
    }
  }
  if (count_overflow) {
    throw std::overflow_error("operation count");
  }
  return out;
}
} // namespace eez::daily::board
