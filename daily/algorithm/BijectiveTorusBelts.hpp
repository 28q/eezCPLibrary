// https://28q.github.io/eezCPLibrary/daily/algorithm/BijectiveTorusBelts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BijectiveTorusBelts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline unsigned bijective_torus_belts(const Bits &a, unsigned mod) {
  auto [h, w] = detail::shape(a);
  if (!mod) {
    throw std::invalid_argument("zero modulus");
  }
  int n = h * w;
  std::vector<int> p(n, -1), edges(n);
  auto root = [&](int i) {
    int r = i;
    while (p[r] >= 0) {
      r = p[r];
    }
    while (i != r) {
      int q = p[i];
      p[i] = r;
      i = q;
    }
    return r;
  };
  for (int i = 0; i < n; ++i) {
    int r = i / w, c = i % w, dy = 0, dx = 0;
    switch (a[r][c]) {
    case '|':
      dy = 1;
      break;
    case '-':
      dx = 1;
      break;
    case '/':
      dy = 1;
      dx = -1;
      break;
    case '\\':
      dy = dx = 1;
      break;
    default:
      throw std::invalid_argument("belt");
    }
    auto wrap = [](int x, int z) { return x < 0 ? z - 1 : x == z ? 0 : x; };
    int u = root(wrap(r + dy, h) * w + wrap(c + dx, w)),
        v = root(wrap(r - dy, h) * w + wrap(c - dx, w));
    if (u != v) {
      if (p[u] > p[v]) {
        std::swap(u, v);
      }
      p[u] += p[v];
      p[v] = u;
      edges[u] += edges[v];
    }
    ++edges[u];
  }
  std::uint64_t ans = 1 % mod;
  for (int i = 0; i < n; ++i) {
    if (p[i] < 0) {
      if (edges[i] != -p[i]) {
        return 0;
      }
      ans = ans * 2 % mod;
    }
  }
  return unsigned(ans);
}
} // namespace eez::daily::board
