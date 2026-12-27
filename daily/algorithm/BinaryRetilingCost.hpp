// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryRetilingCost.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryRetilingCost.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t binary_retiling_cost(const Bits &a, const Bits &b, int flip, int sw) {
  auto [h, w] = detail::bits(a);
  if (detail::bits(b) != detail::Shape{h, w} || flip < 0 || sw < 0) {
    throw std::invalid_argument("board or cost");
  }
  using I = std::int64_t;
  std::vector<Cell> p, q;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (a[i][j] != b[i][j]) {
        (a[i][j] == '1' ? p : q).push_back({i, j});
      }
    }
  }
  int n = std::max(p.size(), q.size());
  auto cost = [&](int i, int j) -> I {
    if (i >= int(p.size()) || j >= int(q.size())) {
      return flip;
    }
    I d = std::abs(p[i].r - q[j].r) + std::int64_t(std::abs(p[i].c - q[j].c));
    return std::min(I(2) * flip, d * sw);
  };
  std::vector<I> u(n + 1), v(n + 1);
  std::vector<int> match(n + 1), parent(n + 1);
  for (int i = 1; i <= n; ++i) {
    match[0] = i;
    int j = 0;
    std::vector<I> gap(n + 1, std::numeric_limits<I>::max());
    std::vector<bool> used(n + 1);
    do {
      used[j] = true;
      int k = match[j];
      I d = std::numeric_limits<I>::max();
      int best = 0;
      for (int z = 1; z <= n; ++z) {
        if (!used[z]) {
          I red = cost(k - 1, z - 1) - u[k] - v[z];
          if (red < gap[z]) {
            gap[z] = red;
            parent[z] = j;
          }
          if (gap[z] < d) {
            d = gap[z];
            best = z;
          }
        }
      }
      for (int z = 0; z <= n; ++z) {
        if (used[z]) {
          u[match[z]] += d;
          v[z] -= d;
        } else {
          gap[z] -= d;
        }
      }
      j = best;
    } while (match[j]);
    do {
      int t = parent[j];
      match[j] = match[t];
      j = t;
    } while (j);
  }
  return -v[0];
}
} // namespace eez::daily::board
