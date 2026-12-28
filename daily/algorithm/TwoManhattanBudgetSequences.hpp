// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoManhattanBudgetSequences.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoManhattanBudgetSequences.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int two_manhattan_budget_sequences(const std::vector<int> &p, const std::vector<int> &q,
                                          int a, int b) {
  constexpr int mod = 998244353;
  if (p.size() != q.size() || a < 0 || b < 0) {
    throw std::invalid_argument("dimension or radius mismatch");
  }
  if (a > std::numeric_limits<int>::max() / 4 || b > std::numeric_limits<int>::max() / 4) {
    throw std::length_error("budget too large");
  }
  if (p.empty()) {
    return 1;
  }
  using V = std::vector<int>;
  using T = std::vector<V>;
  T prev(a + 1, V(b + 1));
  prev[0][0] = 1;
  auto get = [&](const T &tab, int i, int j) {
    return i >= 0 && i <= a && j >= 0 && j <= b ? tab[i][j] : 0;
  };
  for (std::size_t k = 0; k < p.size(); ++k) {
    auto diff = std::int64_t(p[k]) - q[k];
    if (diff < 0) {
      diff = -diff;
    }
    if (diff > std::int64_t(a) + b) {
      return 0;
    }
    int gap = int(diff);
    T diag(a + 1, V(b + 1)), anti = diag, next = diag;
    for (int i = 0; i <= a; ++i) {
      for (int j = 0; j <= b; ++j) {
        diag[i][j] = (prev[i][j] + get(diag, i - 1, j - 1)) % mod;
        anti[i][j] = (prev[i][j] + get(anti, i - 1, j + 1)) % mod;
      }
    }
    for (int i = 0; i <= a; ++i) {
      for (int j = 0; j <= b; ++j) {
        int lo = std::max(0, gap - j), hi = std::min(gap, i);
        std::int64_t v = get(diag, i - gap - 1, j - 1) + get(diag, i - 1, j - gap - 1);
        if (lo <= hi) {
          v += get(anti, i - lo, j - gap + lo) - get(anti, i - hi - 1, j - gap + hi + 1);
        }
        next[i][j] = int((v + mod) % mod);
      }
    }
    prev.swap(next);
  }
  int sum = 0;
  for (const auto &row : prev) {
    for (int x : row) {
      sum = (sum + x) % mod;
    }
  }
  return sum;
}
} // namespace eez::daily
