// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveRoomRun.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveRoomRun.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ConsecutiveRoomVisit {
  int start;
  std::vector<Cell> path;
};
inline ConsecutiveRoomVisit consecutive_room_run(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (!n) {
    throw std::invalid_argument("nonempty");
  }
  std::vector<Cell> pos(n + 1, Cell{-1, -1});
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int x = a[r][c];
      if (x < 1 || x > n || pos[x].r != -1) {
        throw std::invalid_argument("permutation");
      }
      pos[x] = {r, c};
    }
  }
  int b = 1, len = 1, start = 1;
  for (int i = 1; i <= n; ++i) {
    if (i < n && std::abs(pos[i].r - pos[i + 1].r) + std::abs(pos[i].c - pos[i + 1].c) == 1) {
      continue;
    }
    if (i - start + 1 > len) {
      b = start;
      len = i - start + 1;
    }
    start = i + 1;
  }
  return {b, {pos.begin() + b, pos.begin() + b + len}};
}
} // namespace eez::daily::board
