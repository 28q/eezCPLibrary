// https://28q.github.io/eezCPLibrary/daily/algorithm/GuillotineSquareCuts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuillotineSquareCuts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct IntegerRectCut {
  int top, left, height, width;
  bool horizontal;
  int offset;
};
inline std::vector<IntegerRectCut> guillotine_square_cuts(int h, int w) {
  if (h < 1 || w < 1 || h > 500 || w > 500) {
    throw std::invalid_argument("size 1..500");
  }
  std::vector<std::vector<int>> d(h + 1, std::vector<int>(w + 1)), split = d;
  for (int a = 1; a <= h; ++a) {
    for (int b = 1; b <= w; ++b) {
      if (a == b) {
        continue;
      }
      int best = a * b;
      for (int t = 1; t <= a / 2; ++t) {
        int v = d[t][b] + d[a - t][b] + 1;
        if (v < best) {
          best = v;
          split[a][b] = t;
        }
      }
      for (int t = 1; t <= b / 2; ++t) {
        int v = d[a][t] + d[a][b - t] + 1;
        if (v < best) {
          best = v;
          split[a][b] = -t;
        }
      }
      d[a][b] = best;
    }
  }
  std::vector<IntegerRectCut> out;
  auto walk = [&](auto &&self, int y, int x, int a, int b) -> void {
    int p = split[a][b];
    if (p > 0) {
      out.push_back({y, x, a, b, true, p});
      self(self, y, x, p, b);
      self(self, y + p, x, a - p, b);
    } else if (p < 0) {
      p = -p;
      out.push_back({y, x, a, b, false, p});
      self(self, y, x, a, p);
      self(self, y, x + p, a, b - p);
    }
  };
  walk(walk, 0, 0, h, w);
  return out;
}
} // namespace eez::daily::board
