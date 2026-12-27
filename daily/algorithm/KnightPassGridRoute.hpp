// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightPassGridRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightPassGridRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int knight_pass_grid_route(const Bits &a, Cell s, Cell t, int k) {
  auto [h, w] = detail::bits(a);
  for (auto [r, c] : {s, t}) {
    if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] == '1') {
      throw std::invalid_argument("endpoint");
    }
  }
  if (k < 0) {
    throw std::invalid_argument("negative knight budget");
  }
  int n = h * w;
  k = std::min(k, n - 1);
  if (std::int64_t(n) * (k + 1) > 20000000) {
    throw std::length_error("states");
  }
  int src = s.r * w + s.c, dst = t.r * w + t.c;
  std::vector<int> dist(n * (k + 1), -1), q{src};
  dist[src] = 0;
  constexpr int dy[] = {-1, 0, 1, 0, -2, -2, -1, -1, 1, 1, 2, 2},
                dx[] = {0, 1, 0, -1, -1, 1, -2, 2, -2, 2, -1, 1};
  for (std::size_t z = 0; z < q.size(); ++z) {
    int u = q[z], i = u % n, used = u / n;
    if (i == dst) {
      return dist[u];
    }
    for (int d = 0; d < (used == k ? 4 : 12); ++d) {
      int y = i / w + dy[d], x = i % w + dx[d];
      if (y < 0 || y >= h || x < 0 || x >= w || a[y][x] == '1') {
        continue;
      }
      int j = (used + (d >= 4)) * n + y * w + x;
      if (dist[j] < 0) {
        dist[j] = dist[u] + 1;
        q.push_back(j);
      }
    }
  }
  return -1;
}
} // namespace eez::daily::board
