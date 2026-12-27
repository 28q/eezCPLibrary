// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSpiralShortcuts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSpiralShortcuts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<std::pair<int, int>>> increasing_spiral_shortcuts(int n, int k) {
  if (n < 1 || n > 9999 || n % 2 == 0) {
    throw std::invalid_argument("odd board");
  }
  if (k < n - 1 || k > n * n - 1 || k % 2 != 0) {
    return {};
  }
  auto first = [&](int layer) {
    int z = n - 2 * layer;
    return n * n - z * z + 1;
  };
  auto point = [&](int label) {
    int lo = 0, hi = n / 2;
    while (lo < hi) {
      int m = (lo + hi + 1) / 2;
      if (first(m) <= label) {
        lo = m;
      } else {
        hi = m - 1;
      }
    }
    int side = n - 2 * lo - 1, t = label - first(lo);
    if (t <= side) {
      return Cell{lo, lo + t};
    }
    if (t <= 2 * side) {
      return Cell{lo + t - side, lo + side};
    }
    if (t <= 3 * side) {
      return Cell{lo + side, lo + 3 * side - t};
    }
    return Cell{lo + 4 * side - t, lo};
  };
  auto number = [&](Cell p) {
    int m = std::min({p.r, p.c, n - 1 - p.r, n - 1 - p.c}), d = n - 2 * m - 1, f = first(m);
    if (p.r == m) {
      return f + p.c - m;
    }
    if (p.c == m + d) {
      return f + d + p.r - m;
    }
    if (p.r == m + d) {
      return f + 3 * d - p.c + m;
    }
    return f + 4 * d - p.r + m;
  };
  auto dist = [&](Cell p) { return std::abs(p.r - n / 2) + std::abs(p.c - n / 2); };
  int lo = 1, hi = n * n;
  while (lo < hi) {
    int m = (lo + hi) / 2;
    if (m - 1 + dist(point(m)) >= k) {
      hi = m;
    } else {
      lo = m + 1;
    }
  }
  int cur = lo;
  Cell p = point(cur);
  std::vector<std::pair<int, int>> out;
  while (dist(p)) {
    int next = INT32_MAX;
    Cell target{};
    for (int d = 0; d < 4; ++d) {
      Cell q{p.r + detail::dr[d], p.c + detail::dc[d]};
      if (q.r >= 0 && q.r < n && q.c >= 0 && q.c < n && dist(q) < dist(p)) {
        int v = number(q);
        if (cur < v && v < next) {
          next = v;
          target = q;
        }
      }
    }
    if (next == INT32_MAX) {
      throw std::logic_error("spiral descent");
    }
    if (next != cur + 1) {
      out.emplace_back(cur, next);
    }
    cur = next;
    p = target;
  }
  return out;
}
} // namespace eez::daily::board
