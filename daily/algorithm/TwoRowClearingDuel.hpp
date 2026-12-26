// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowClearingDuel.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowClearingDuel.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ClearingDuel {
  std::int64_t second_score;
  int first_down, second_down;
};
inline ClearingDuel two_row_clearing_duel(const Matrix &g) {
  auto [h, w] = detail::shape(g);
  if (h != 2 || !w) {
    throw std::invalid_argument("two nonempty rows");
  }
  for (auto &row : g) {
    for (auto x : row) {
      if (x < 0) {
        throw std::invalid_argument("negative score");
      }
    }
  }
  std::int64_t upper = 0, lower = 0;
  for (int x : g[0]) {
    upper += x;
  }
  ClearingDuel best{std::numeric_limits<std::int64_t>::max(), 0, 0};
  for (int c = 0; c < w; ++c) {
    upper -= g[0][c];
    auto score = std::max(upper, lower);
    if (score < best.second_score) {
      best = {score, c, upper >= lower ? w - 1 : 0};
    }
    lower += g[1][c];
  }
  return best;
}
} // namespace eez::daily::board
