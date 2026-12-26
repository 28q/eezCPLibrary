// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftTurningFloorCleaner.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftTurningFloorCleaner.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FloorCleanerState {
  Bits board;
  int cleaned;
  Cell position;
  int direction;
};
inline FloorCleanerState left_turning_floor_cleaner(Bits g, Cell p, int d) {
  auto [h, w] = detail::shape(g);
  auto inside = [&](int i, int j) { return i >= 0 && i < h && j >= 0 && j < w; };
  if (!inside(p.r, p.c) || d < 0 || d >= 4 || g[p.r][p.c] == '#') {
    throw std::invalid_argument("start");
  }
  for (auto &row : g) {
    for (char ch : row) {
      if (ch != '.' && ch != '#') {
        throw std::invalid_argument("floor");
      }
    }
  }
  int count = 0;
  for (;;) {
    if (g[p.r][p.c] == '.') {
      g[p.r][p.c] = 'o';
      ++count;
    }
    bool moved = false;
    for (int turn = 1; turn <= 4; ++turn) {
      int dir = (d + 4 - turn) % 4, r = p.r + detail::dr[dir], c = p.c + detail::dc[dir];
      if (inside(r, c) && g[r][c] == '.') {
        d = dir;
        p = {r, c};
        moved = true;
        break;
      }
    }
    if (moved) {
      continue;
    }
    int r = p.r - detail::dr[d], c = p.c - detail::dc[d];
    if (!inside(r, c) || g[r][c] == '#') {
      break;
    }
    p = {r, c};
  }
  return {std::move(g), count, p, d};
}
} // namespace eez::daily::board
