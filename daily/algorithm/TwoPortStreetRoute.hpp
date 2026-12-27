// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPortStreetRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPortStreetRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> two_port_street_route(const Matrix &a, Cell s, Cell t) {
  auto [h, w] = detail::shape(a);
  for (auto &r : a) {
    for (int v : r) {
      if (v < 1 || v > 6) {
        throw std::invalid_argument("tile");
      }
    }
  }
  for (Cell p : {s, t}) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::out_of_range("cell");
    }
  }
  constexpr int ports[] = {0, 10, 5, 12, 6, 9, 3};
  int source = s.r * w + s.c, target = t.r * w + t.c;
  std::vector<int> q{source}, prev(h * w, -1);
  prev[source] = source;
  for (std::size_t i = 0; i < q.size() && prev[target] < 0; ++i) {
    int v = q[i], r = v / w, c = v % w;
    for (int d = 0; d < 4; ++d) {
      int x = r + detail::dr[d], y = c + detail::dc[d];
      if (x < 0 || x >= h || y < 0 || y >= w || !(ports[a[r][c]] >> d & 1) ||
          !(ports[a[x][y]] >> ((d + 2) % 4) & 1) || prev[x * w + y] >= 0) {
        continue;
      }
      prev[x * w + y] = v;
      q.push_back(x * w + y);
    }
  }
  if (prev[target] < 0) {
    return {};
  }
  std::vector<Cell> z;
  for (int p = target;; p = prev[p]) {
    z.push_back({p / w, p % w});
    if (p == source) {
      break;
    }
  }
  std::reverse(z.begin(), z.end());
  return z;
}
} // namespace eez::daily::board
