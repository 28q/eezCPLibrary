// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedMonotonePrize.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedMonotonePrize.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::optional<std::int64_t>> budgeted_monotone_prize(const Matrix &a,
                                                                        const Matrix &v, int cap) {
  auto [h, w] = detail::shape(a);
  if (detail::shape(v) != detail::Shape{h, w} || cap < 0 ||
      cap == std::numeric_limits<int>::max()) {
    throw std::invalid_argument("shape/budget");
  }
  using I = std::int64_t;
  const I neg = std::numeric_limits<I>::min();
  std::vector<std::optional<I>> z(cap + 1);
  if (!h || !w) {
    return z;
  }
  std::vector<std::vector<I>> d(w, std::vector<I>(cap + 1, neg));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int fee = a[i][j];
      if (fee < 0) {
        throw std::invalid_argument("negative fee");
      }
      std::vector<I> next(cap + 1, neg);
      if (i == 0 && j == 0) {
        if (fee <= cap) {
          next[fee] = v[i][j];
        }
      } else {
        for (int c = fee; c <= cap; ++c) {
          I best = std::max(d[j][c - fee], j ? d[j - 1][c - fee] : neg);
          if (best != neg) {
            next[c] = best + v[i][j];
          }
        }
      }
      d[j].swap(next);
    }
  }
  I best = neg;
  for (int c = 0; c <= cap; ++c) {
    best = std::max(best, d.back()[c]);
    if (best != neg) {
      z[c] = best;
    }
  }
  return z;
}
} // namespace eez::daily::board
