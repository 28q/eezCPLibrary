// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactRightEdgeMaze.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactRightEdgeMaze.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> exact_right_edge_maze(int h, int w, int k) {
  if (h < 1 || w < 1 || std::int64_t(h) * w >= std::numeric_limits<int>::max()) {
    throw std::invalid_argument("shape");
  }
  if (k < h || k > h * w || (k - h) % 2 || (h == 1 && k != 1)) {
    return std::nullopt;
  }
  int extra = (k - h) / 2;
  std::vector<Cell> path;
  path.reserve(k);
  path.push_back({0, w - 1});
  auto move = [&](int dr, int dc) {
    auto [r, c] = path.back();
    path.push_back({r + dr, c + dc});
  };
  auto pair = [&](int d) {
    for (int j = 0; j < d; ++j) {
      move(0, -1);
    }
    move(1, 0);
    for (int j = 0; j < d; ++j) {
      move(0, 1);
    }
  };
  int r = 0;
  while (r + 1 < h && !(h % 2 && r == h - 3)) {
    int d = std::min(extra, w - 1);
    pair(d);
    extra -= d;
    r += 2;
    if (r < h) {
      move(1, 0);
    }
  }
  if (h % 2 && h >= 3) {
    if (extra <= w - 1) {
      pair(extra);
      move(1, 0);
    } else {
      extra -= w - 1;
      for (int c = w - 1; c > 0; --c) {
        move(0, -1);
      }
      move(1, 0);
      int c = 0;
      while (extra > 0) {
        move(1, 0);
        move(0, 1);
        move(-1, 0);
        ++c;
        --extra;
        move(0, 1);
        ++c;
      }
      while (c + 1 < w) {
        move(0, 1);
        ++c;
      }
      move(1, 0);
    }
  }
  return path;
}
} // namespace eez::daily::board
