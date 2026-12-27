// https://28q.github.io/eezCPLibrary/daily/algorithm/TransparentDotFolds.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransparentDotFolds.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
struct TransparentFoldResult {
  std::vector<std::pair<std::int64_t, std::int64_t>> dots;
  std::vector<std::size_t> counts;
};
inline TransparentFoldResult transparent_dot_folds(const std::vector<Cell> &p,
                                                   const std::vector<std::pair<char, int>> &folds) {
  using I = std::int64_t;
  std::set<std::pair<I, I>> a;
  for (auto x : p) {
    a.emplace(x.r, x.c);
  }
  TransparentFoldResult out;
  for (auto [d, k] : folds) {
    if (d != 'x' && d != 'y') {
      throw std::invalid_argument("fold axis");
    }
    std::set<std::pair<I, I>> b;
    for (auto [r, c] : a) {
      auto &x = d == 'x' ? c : r;
      if (x > k) {
        x = I(2) * k - x;
      }
      b.emplace(r, c);
    }
    a.swap(b);
    out.counts.push_back(a.size());
  }
  out.dots.assign(a.begin(), a.end());
  return out;
}
} // namespace eez::daily::board
