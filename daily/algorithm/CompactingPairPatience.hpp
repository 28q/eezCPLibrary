// https://28q.github.io/eezCPLibrary/daily/algorithm/CompactingPairPatience.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompactingPairPatience.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CompactPatienceSolution {
  int left;
  std::vector<std::pair<int, int>> removals;
};
inline CompactPatienceSolution compacting_pair_patience(const std::vector<int> &a, int w) {
  int n = a.size();
  if (n > 22 || w < 1) {
    throw std::invalid_argument("size");
  }
  unsigned all = (1U << n) - 1;
  std::vector<signed char> d(all + 1, -1);
  auto moves = [&](unsigned m, auto fn) {
    std::vector<int> v;
    for (int i = 0; i < n; ++i) {
      if (m >> i & 1U) {
        v.push_back(i);
      }
    }
    for (int i = 0; i < int(v.size()); ++i) {
      for (int j = 0; j < i; ++j) {
        if (i / w - j / w <= 1 && std::abs(i % w - j % w) <= 1 && a[v[i]] == a[v[j]]) {
          if (fn(v[j], v[i], m ^ (1U << v[j]) ^ (1U << v[i]))) {
            return;
          }
        }
      }
    }
  };
  auto rec = [&](auto &&self, unsigned m) -> int {
    if (d[m] >= 0) {
      return d[m];
    }
    int best = std::popcount(m);
    moves(m, [&](int, int, unsigned s) {
      best = std::min(best, self(self, s));
      return best == std::popcount(m) % 2;
    });
    d[m] = static_cast<signed char>(best);
    return best;
  };
  CompactPatienceSolution z{rec(rec, all), {}};
  unsigned m = all;
  while (std::popcount(m) > z.left) {
    moves(m, [&](int i, int j, unsigned s) {
      if (rec(rec, s) != z.left) {
        return false;
      }
      z.removals.emplace_back(i, j);
      m = s;
      return true;
    });
  }
  return z;
}
} // namespace eez::daily::board
