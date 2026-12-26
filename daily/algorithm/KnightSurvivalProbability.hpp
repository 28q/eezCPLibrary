// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightSurvivalProbability.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightSurvivalProbability.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline long double knight_survival_probability(int h, int w, Cell s, int k) {
  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max() - 1 || s.r < 0 ||
      s.r >= h || s.c < 0 || s.c >= w || k < 0) {
    throw std::invalid_argument("size/start/steps");
  }
  std::vector<long double> a(h * w), b(h * w);
  a[s.r * w + s.c] = 1;
  constexpr int dy[] = {-2, -2, -1, -1, 1, 1, 2, 2}, dx[] = {-1, 1, -2, 2, -2, 2, -1, 1};
  for (int t = 0; t < k; ++t) {
    std::fill(b.begin(), b.end(), 0);
    for (int i = 0; i < h * w; ++i) {
      if (a[i] == 0) {
        continue;
      }
      for (int d = 0; d < 8; ++d) {
        auto r = std::int64_t(i / w) + dy[d], c = std::int64_t(i % w) + dx[d];
        if (r >= 0 && r < h && c >= 0 && c < w) {
          b[r * w + c] += a[i] / 8;
        }
      }
    }
    a.swap(b);
  }
  long double p = 0;
  for (auto x : a) {
    p += x;
  }
  return p;
}
} // namespace eez::daily::board
