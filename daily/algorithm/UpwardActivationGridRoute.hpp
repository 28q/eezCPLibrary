// https://28q.github.io/eezCPLibrary/daily/algorithm/UpwardActivationGridRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpwardActivationGridRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t upward_activation_grid_route(const Matrix &a, const Matrix &b, Cell s, Cell t,
                                                 int start = 1, int unit = 1) {
  auto [h, wm] = detail::shape(a);
  auto [hb, wb] = detail::shape(b);
  int w = wm + 1;
  if (h <= 0 || hb != h - 1 || (hb && wb != w) || start < 0 || unit < 0) {
    throw std::invalid_argument("edge shape/cost");
  }
  if (std::int64_t(h) * w > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("two layers");
  }
  for (const auto &v : a) {
    for (int x : v) {
      if (x < 0) {
        throw std::invalid_argument("cost");
      }
    }
  }
  for (const auto &v : b) {
    for (int x : v) {
      if (x < 0) {
        throw std::invalid_argument("cost");
      }
    }
  }
  for (auto p : {s, t}) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::out_of_range("cell");
    }
  }
  int n = h * w;
  using I = std::int64_t;
  using E = std::pair<I, int>;
  std::vector<I> d(2 * n, std::numeric_limits<I>::max());
  std::priority_queue<E, std::vector<E>, std::greater<E>> q;
  int src = s.r * w + s.c, goal = t.r * w + t.c;
  d[src] = 0;
  q.push({0, src});
  while (!q.empty()) {
    auto [v, z] = q.top();
    q.pop();
    if (d[z] != v) {
      continue;
    }
    if (z == goal) {
      return v;
    }
    int p = z % n, r = p / w, c = p % w;
    auto relax = [&](int k, int weight) {
      I nv = v + weight;
      if (nv < d[k]) {
        d[k] = nv;
        q.push({nv, k});
      }
    };
    if (z < n) {
      if (c) {
        relax(p - 1, a[r][c - 1]);
      }
      if (c + 1 < w) {
        relax(p + 1, a[r][c]);
      }
      if (r + 1 < h) {
        relax(p + w, b[r][c]);
      }
      relax(p + n, start);
    } else {
      relax(p, 0);
      if (r) {
        relax(z - w, unit);
      }
    }
  }
  throw std::logic_error("connected");
}
} // namespace eez::daily::board
