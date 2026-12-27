// https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularPaintingDuel.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularPaintingDuel.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int triangular_painting_duel(int s, Cell a, Cell b, const std::vector<Cell> &blocked) {
  if (s < 2 || s > 6) {
    throw std::invalid_argument("triangle size");
  }
  auto id = [&](Cell p) {
    if (p.r < 0 || p.r >= s || p.c < 0 || p.c > 2 * p.r) {
      throw std::invalid_argument("triangle room");
    }
    return p.r * p.r + p.c;
  };
  int x = id(a), y = id(b);
  if (x == y) {
    throw std::invalid_argument("same start");
  }
  using U = std::uint64_t;
  U used = (U{1} << x) | (U{1} << y);
  for (Cell p : blocked) {
    U bit = U{1} << id(p);
    if (used & bit) {
      throw std::invalid_argument("duplicate block");
    }
    used |= bit;
  }
  std::vector<U> nb(s * s);
  for (int r = 0; r < s; ++r) {
    for (int c = 0; c <= 2 * r; ++c) {
      int i = r * r + c;
      auto append = [&](int j) { nb[i] |= U{1} << j; };
      if (c) {
        append(i - 1);
      }
      if (c < 2 * r) {
        append(i + 1);
      }
      if ((c % 2) == 0) {
        if (r + 1 < s) {
          append((r + 1) * (r + 1) + c + 1);
        }
      } else {
        append((r - 1) * (r - 1) + c - 1);
      }
    }
  }
  auto solve = [&](auto &&self, int u, int v, U occ, bool passed) -> int {
    U moves = nb[u] & ~occ;
    if (!moves) {
      return passed ? 0 : -self(self, v, u, occ, true);
    }
    int best = -100;
    while (moves) {
      int q = std::countr_zero(moves);
      moves &= moves - 1;
      best = std::max(best, 1 - self(self, v, q, occ | (U{1} << q), false));
    }
    return best;
  };
  return solve(solve, x, y, used, false);
}
} // namespace eez::daily::board
