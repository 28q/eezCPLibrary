// https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleDoorMazeRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToggleDoorMazeRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int toggle_door_maze_route(const Bits &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("states");
  }
  int s = -1, t = -1;
  for (int i = 0; i < n; ++i) {
    char x = a[i / w][i % w];
    if (x == 'S' || x == 'G') {
      int &p = x == 'S' ? s : t;
      if (p >= 0) {
        throw std::invalid_argument("duplicate");
      }
      p = i;
    } else if (x != '.' && x != '#' && x != '?' && x != 'o' && x != 'x') {
      throw std::invalid_argument("maze");
    }
  }
  if (s < 0 || t < 0) {
    throw std::invalid_argument("missing endpoint");
  }
  std::vector<int> d(n * 2, -1);
  std::queue<int> q;
  d[s * 2] = 0;
  q.push(s * 2);
  while (!q.empty()) {
    int i = q.front();
    q.pop();
    int v = i / 2, f = i & 1;
    if (v == t) {
      return d[i];
    }
    for (int k = 0; k < 4; ++k) {
      int r = v / w + detail::dr[k], c = v % w + detail::dc[k];
      if (r < 0 || r >= h || c < 0 || c >= w) {
        continue;
      }
      char x = a[r][c];
      if (x == '#' || (x == 'x' && !f) || (x == 'o' && f)) {
        continue;
      }
      int j = (r * w + c) * 2 + (f ^ (x == '?'));
      if (d[j] < 0) {
        d[j] = d[i] + 1;
        q.push(j);
      }
    }
  }
  return -1;
}
} // namespace eez::daily::board
