// https://28q.github.io/eezCPLibrary/daily/algorithm/UncoveredDominoObjectives.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UncoveredDominoObjectives.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/MinCostFlow.hpp"
namespace eez::daily::board {
inline std::int64_t uncovered_domino_sum(const std::vector<std::vector<std::int64_t>> &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (n > 2000) {
    throw std::length_error("sum board");
  }
  using L = std::int64_t;
  L total = 0;
  for (auto &row : a) {
    for (L x : row) {
      if (x < -1000000000000LL || x > 1000000000000LL) {
        throw std::out_of_range("score");
      }
      total += x;
    }
  }
  eez::daily::MinCostFlow f(n + 2);
  for (int i = 0; i < n; ++i) {
    int r = i / w, c = i % w;
    if ((r + c) % 2) {
      f.add_edge(i, n + 1, 1, 0);
    } else {
      f.add_edge(n, i, 1, 0);
      for (int k = 0; k < 4; ++k) {
        int y = r + detail::dr[k], x = c + detail::dc[k];
        if (y >= 0 && y < h && x >= 0 && x < w) {
          f.add_edge(i, y * w + x, 1, a[r][c] + a[y][x]);
        }
      }
    }
  }
  L best = total;
  for (auto p : f.slope(n, n + 1, n / 2)) {
    best = std::max<L>(best, total - p.cost);
  }
  return best;
}
inline std::uint64_t uncovered_domino_xor(const std::vector<std::vector<std::uint64_t>> &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (n > 20) {
    throw std::length_error("xor board");
  }
  using U = std::uint64_t;
  auto f = [&](auto &&self, int i, unsigned used, U x) -> U {
    if (i == n) {
      return x;
    }
    if (used >> i & 1) {
      return self(self, i + 1, used, x);
    }
    U best = self(self, i + 1, used, x ^ a[i / w][i % w]);
    if (i % w + 1 < w && !(used >> (i + 1) & 1)) {
      best = std::max(best, self(self, i + 1, used | (1u << (i + 1)), x));
    }
    if (i + w < n && !(used >> (i + w) & 1)) {
      best = std::max(best, self(self, i + 1, used | (1u << (i + w)), x));
    }
    return best;
  };
  return f(f, 0, 0, 0);
}
} // namespace eez::daily::board
