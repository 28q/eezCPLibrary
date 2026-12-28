// https://28q.github.io/eezCPLibrary/daily/algorithm/ExposedDiscPairRemoval.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExposedDiscPairRemoval.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct StackedColorDisc {
  int x, y, radius, color;
};
inline std::vector<std::pair<int, int>>
exposed_disc_pair_removal(const std::vector<StackedColorDisc> &a) {
  int n = a.size();
  if (n > 24) {
    throw std::length_error("disc count");
  }
  std::vector<unsigned> above(n);
  for (int i = 0; i < n; ++i) {
    auto p = a[i];
    if (std::abs(std::int64_t(p.x)) > 100000000 || std::abs(std::int64_t(p.y)) > 100000000 ||
        p.radius < 1 || p.radius > 100000000) {
      throw std::invalid_argument("disc");
    }
    for (int j = 0; j < i; ++j) {
      std::int64_t x = std::int64_t(p.x) - a[j].x, y = std::int64_t(p.y) - a[j].y,
                   r = std::int64_t(p.radius) + a[j].radius;
      if (x * x + y * y < r * r) {
        above[i] |= 1U << j;
      }
    }
  }
  unsigned all = (1U << n) - 1;
  std::vector<signed char> d(all + 1, -1);
  auto moves = [&](unsigned m, auto fn) {
    for (int i = 0; i < n; ++i) {
      if ((m >> i & 1U) && !(m & above[i])) {
        for (int j = 0; j < i; ++j) {
          if ((m >> j & 1U) && !(m & above[j]) && a[j].color == a[i].color) {
            if (fn(j, i, m ^ (1U << i) ^ (1U << j))) {
              return;
            }
          }
        }
      }
    }
  };
  auto rec = [&](auto &&self, unsigned m) -> int {
    if (d[m] >= 0) {
      return d[m];
    }
    int best = 0;
    moves(m, [&](int, int, unsigned s) {
      best = std::max(best, 2 + self(self, s));
      return best == std::popcount(m);
    });
    d[m] = static_cast<signed char>(best);
    return best;
  };
  std::vector<std::pair<int, int>> out;
  unsigned m = all;
  while (rec(rec, m)) {
    moves(m, [&](int i, int j, unsigned s) {
      if (2 + rec(rec, s) != d[m]) {
        return false;
      }
      out.emplace_back(i, j);
      m = s;
      return true;
    });
  }
  return out;
}
} // namespace eez::daily::board
