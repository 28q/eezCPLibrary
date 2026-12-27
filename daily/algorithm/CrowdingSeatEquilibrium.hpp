// https://28q.github.io/eezCPLibrary/daily/algorithm/CrowdingSeatEquilibrium.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrowdingSeatEquilibrium.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SeatEquilibrium {
  std::vector<std::string> board;
  int occupied, rounds;
  bool stable;
};
inline SeatEquilibrium crowding_seat_equilibrium(std::vector<std::string> a, int limit) {
  auto [h, w] = detail::shape(a);
  if (limit < 0) {
    throw std::invalid_argument("seat limit");
  }
  int occupied = 0;
  for (auto &r : a) {
    for (char c : r) {
      if (c != '.' && c != '#' && c != 'L') {
        throw std::invalid_argument("seat");
      }
      occupied += c == '#';
    }
  }
  auto b = a;
  int steps = 0;
  for (;;) {
    int changes = 0, next_count = 0;
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        char v = a[r][c];
        if (v != '.') {
          int near = 0;
          for (int y = std::max(0, r - 1); y <= std::min(h - 1, r + 1); ++y) {
            for (int x = std::max(0, c - 1); x <= std::min(w - 1, c + 1); ++x) {
              near += (y != r || x != c) && a[y][x] == '#';
            }
          }
          if (v == 'L' && !near) {
            v = '#';
          } else if (v == '#' && near >= 4) {
            v = 'L';
          }
        }
        b[r][c] = v;
        changes += v != a[r][c];
        next_count += v == '#';
      }
    }
    if (!changes || steps == limit) {
      return {std::move(a), occupied, steps, !changes};
    }
    a.swap(b);
    occupied = next_count;
    ++steps;
  }
}
} // namespace eez::daily::board
