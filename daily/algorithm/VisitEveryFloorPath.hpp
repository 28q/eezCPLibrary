// https://28q.github.io/eezCPLibrary/daily/algorithm/VisitEveryFloorPath.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisitEveryFloorPath.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint64_t visit_every_floor_path(const Bits &g, Cell s, Cell t) {
  auto [h, w] = detail::shape(g);
  std::vector<int> id(h * w, -1);
  int n = 0;
  for (int i = 0; i < h * w; ++i) {
    char c = g[i / w][i % w];
    if (c == '.') {
      id[i] = n++;
      if (n > 20) {
        throw std::invalid_argument("at most 20 floor cells");
      }
    } else if (c != '#') {
      throw std::invalid_argument("cell");
    }
  }
  auto valid = [&](Cell p) {
    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && id[p.r * w + p.c] >= 0;
  };
  if (!valid(s) || !valid(t)) {
    throw std::invalid_argument("endpoints");
  }
  std::vector<unsigned> adj(n);
  for (int v = 0; v < h * w; ++v) {
    if (id[v] < 0) {
      continue;
    }
    for (int d = 0; d < 4; ++d) {
      Cell p{v / w + detail::dr[d], v % w + detail::dc[d]};
      if (valid(p)) {
        adj[id[v]] |= 1u << id[p.r * w + p.c];
      }
    }
  }
  int source = id[s.r * w + s.c], goal = id[t.r * w + t.c];
  auto f = [&](auto &&self, int u, unsigned left) -> std::uint64_t {
    if (u == goal) {
      return left == 0;
    }
    std::uint64_t count = 0;
    auto mask = adj[u] & left;
    while (mask) {
      unsigned b = mask & -mask;
      mask -= b;
      count += self(self, std::countr_zero(b), left ^ b);
    }
    return count;
  };
  return f(f, source, ((1u << n) - 1) ^ (1u << source));
}
} // namespace eez::daily::board
