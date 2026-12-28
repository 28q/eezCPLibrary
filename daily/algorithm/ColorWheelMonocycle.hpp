// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorWheelMonocycle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorWheelMonocycle.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<int> color_wheel_monocycle(const Bits &g, Cell s, Cell t, int colors = 5,
                                                int dir = 0, int initial = 0, int goal = 0) {
  auto [h, w] = detail::shape(g);
  if (colors < 1 || dir < 0 || dir > 3 || initial < 0 || goal < 0 || initial >= colors ||
      goal >= colors) {
    throw std::invalid_argument("wheel");
  }
  for (Cell p : {s, t}) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || g[p.r][p.c] == '#') {
      throw std::invalid_argument("endpoint");
    }
  }
  if (std::int64_t(h) * w * 4 > std::numeric_limits<int>::max() / colors) {
    throw std::length_error("state space");
  }
  auto key = [&](int p, int d, int k) { return (p * 4 + d) * colors + k; };
  int start = key(s.r * w + s.c, dir, initial);
  std::vector<int> dist(h * w * 4 * colors, -1), q{start};
  dist[start] = 0;
  for (std::size_t j = 0; j < q.size(); ++j) {
    int x = q[j], d = x / colors % 4, p = x / colors / 4, k = x % colors;
    if (p == t.r * w + t.c && k == goal) {
      return dist[x];
    }
    auto go = [&](int a) {
      if (dist[a] < 0) {
        dist[a] = dist[x] + 1;
        q.push_back(a);
      }
    };
    go(key(p, (d + 1) % 4, k));
    go(key(p, (d + 3) % 4, k));
    int nr = p / w + detail::dr[d], nc = p % w + detail::dc[d];
    if (nr >= 0 && nr < h && nc >= 0 && nc < w && g[nr][nc] != '#') {
      go(key(nr * w + nc, d, (k + 1) % colors));
    }
  }
  return {};
}
} // namespace eez::daily::board
