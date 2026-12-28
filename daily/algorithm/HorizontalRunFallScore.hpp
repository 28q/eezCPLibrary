// https://28q.github.io/eezCPLibrary/daily/algorithm/HorizontalRunFallScore.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HorizontalRunFallScore.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct HorizontalFallScore {
  Matrix board;
  std::int64_t total;
  std::vector<std::int64_t> rounds;
};
inline HorizontalFallScore horizontal_run_fall_score(Matrix a, int k = 3) {
  auto [h, w] = detail::shape(a);
  if (k <= 0) {
    throw std::invalid_argument("length");
  }
  for (auto &r : a) {
    for (int x : r) {
      if (x < 0) {
        throw std::invalid_argument("score");
      }
    }
  }
  HorizontalFallScore z{{}, 0, {}};
  for (;;) {
    std::int64_t score = 0;
    for (auto &r : a) {
      for (int l = 0; l < w;) {
        int e = l + 1;
        while (e < w && r[e] == r[l]) {
          ++e;
        }
        if (r[l] && e - l >= k) {
          score += std::int64_t(e - l) * r[l];
          std::fill(r.begin() + l, r.begin() + e, 0);
        }
        l = e;
      }
    }
    if (!score) {
      break;
    }
    z.total += score;
    z.rounds.push_back(score);
    for (int j = 0; j < w; ++j) {
      int pos = h;
      for (int i = h - 1; i >= 0; --i) {
        if (a[i][j]) {
          a[--pos][j] = a[i][j];
        }
      }
      while (pos) {
        a[--pos][j] = 0;
      }
    }
  }
  z.board = std::move(a);
  return z;
}
} // namespace eez::daily::board
