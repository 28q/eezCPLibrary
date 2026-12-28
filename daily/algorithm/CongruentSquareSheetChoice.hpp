// https://28q.github.io/eezCPLibrary/daily/algorithm/CongruentSquareSheetChoice.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CongruentSquareSheetChoice.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SquareSheetChoice {
  std::size_t sheet;
  int rows, cols, num, den;
};
inline SquareSheetChoice congruent_square_sheet_choice(const std::vector<std::pair<int, int>> &a,
                                                       int k) {
  using I = std::int64_t;
  if (a.empty() || k < 1 || k > 1000000) {
    throw std::invalid_argument("sheets/count");
  }
  SquareSheetChoice best{0, 0, 0, 0, 1};
  for (std::size_t i = 0; i < a.size(); ++i) {
    auto [w, h] = a[i];
    if (w < 1 || h < 1 || w > 1000000 || h > 1000000) {
      throw std::invalid_argument("sheet");
    }
    for (int c = 1; c <= k; ++c) {
      int r = (k + c - 1) / c;
      int p = w, d = c;
      if (I(h) * c < I(w) * r) {
        p = h;
        d = r;
      }
      if (I(best.num) * d < I(p) * best.den) {
        best = {i, r, c, p, d};
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
