// https://28q.github.io/eezCPLibrary/daily/algorithm/RelativeTurnOverrideRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RelativeTurnOverrideRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
inline std::int64_t relative_turn_override_route(const Matrix &a, Cell s, Cell t, int dir,
                                                 std::array<int, 4> cost) {
  auto [h, w] = detail::shape(a);
  if (std::int64_t(h) * w > std::numeric_limits<int>::max() / 4) {
    throw std::length_error("states");
  }
  for (auto p : {s, t}) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::out_of_range("cell");
    }
  }
  if (dir < 0 || dir > 3 || *std::min_element(cost.begin(), cost.end()) < 0) {
    throw std::invalid_argument("direction/cost");
  }
  for (auto &r : a) {
    for (auto x : r) {
      if (x < 0 || x > 4) {
        throw std::invalid_argument("command");
      }
    }
  }
  using I = std::int64_t;
  using E = std::pair<I, int>;
  std::vector<I> d(4 * h * w, std::numeric_limits<I>::max());
  std::priority_queue<E, std::vector<E>, std::greater<E>> q;
  int src = 4 * (s.r * w + s.c) + dir;
  d[src] = 0;
  q.emplace(0, src);
  while (!q.empty()) {
    auto [v, k] = q.top();
    q.pop();
    if (v != d[k]) {
      continue;
    }
    int p = k / 4;
    if (p / w == t.r && p % w == t.c) {
      return v;
    }
    for (int op = 0; op < 4; ++op) {
      int u = (k % 4 + op) % 4, r = p / w + detail::dr[u], c = p % w + detail::dc[u];
      if (r < 0 || r >= h || c < 0 || c >= w) {
        continue;
      }
      int z = 4 * (r * w + c) + u;
      auto nv = v + (a[p / w][p % w] == op ? 0 : cost[op]);
      if (nv < d[z]) {
        d[z] = nv;
        q.emplace(nv, z);
      }
    }
  }
  throw std::logic_error("connected");
}
} // namespace eez::daily::board
