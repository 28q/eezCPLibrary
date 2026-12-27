// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareSumBudgetWindow.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareSumBudgetWindow.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct BudgetSquare {
  int size;
  std::optional<Cell> first;
};
inline BudgetSquare square_sum_budget_window(const Matrix &a, std::int64_t budget) {
  auto [h, w] = detail::shape(a);
  using I = std::int64_t;
  std::vector<std::vector<I>> p(h + 1, std::vector<I>(w + 1));
  BudgetSquare out{0, {}};
  for (int r = 1; r <= h; ++r) {
    I sum = 0;
    for (int c = 1; c <= w; ++c) {
      if (a[r - 1][c - 1] < 0) {
        throw std::invalid_argument("negative cell");
      }
      sum += a[r - 1][c - 1];
      p[r][c] = p[r - 1][c] + sum;
      int d = out.size + 1;
      if (d <= r && d <= c && p[r][c] - p[r - d][c] - p[r][c - d] + p[r - d][c - d] <= budget) {
        out = {d, Cell{r - d, c - d}};
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
