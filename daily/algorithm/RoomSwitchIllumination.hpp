// https://28q.github.io/eezCPLibrary/daily/algorithm/RoomSwitchIllumination.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoomSwitchIllumination.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct RoomSwitchResult {
  Bits lit, visited;
};
inline RoomSwitchResult
room_switch_illumination(int h, int w, const std::vector<std::pair<Cell, Cell>> &switches) {
  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max() - 1) {
    throw std::invalid_argument("dimensions");
  }
  auto inside = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w; };
  std::vector<std::vector<Cell>> wires(h * w);
  for (auto [p, q] : switches) {
    if (!inside(p.r, p.c) || !inside(q.r, q.c)) {
      throw std::invalid_argument("room");
    }
    wires[p.r * w + p.c].push_back(q);
  }
  Bits lit(h, std::string(w, '0')), visited = lit;
  std::queue<Cell> work;
  auto enter = [&](int r, int c) {
    if (lit[r][c] == '1' && visited[r][c] == '0') {
      visited[r][c] = '1';
      work.push({r, c});
    }
  };
  auto neighbors = [&](int r, int c, auto f) {
    for (int d = 0; d < 4; ++d) {
      int nr = r + detail::dr[d], nc = c + detail::dc[d];
      if (inside(nr, nc)) {
        f(nr, nc);
      }
    }
  };
  lit[0][0] = '1';
  enter(0, 0);
  while (!work.empty()) {
    auto [r, c] = work.front();
    work.pop();
    for (auto [i, j] : wires[r * w + c]) {
      if (lit[i][j] == '0') {
        lit[i][j] = '1';
        neighbors(i, j, [&](int x, int y) {
          if (visited[x][y] == '1') {
            enter(i, j);
          }
        });
      }
    }
    neighbors(r, c, enter);
  }
  return {std::move(lit), std::move(visited)};
}
} // namespace eez::daily::board
