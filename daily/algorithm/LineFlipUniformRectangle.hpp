// https://28q.github.io/eezCPLibrary/daily/algorithm/LineFlipUniformRectangle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineFlipUniformRectangle.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FlipRectangle {
  Cell corner{0, 0};
  int height = 0, width = 0;
  std::string row_flip, col_flip;
};
inline FlipRectangle line_flip_uniform_rectangle(const Bits &a) {
  auto [h, w] = detail::bits(a);
  FlipRectangle z;
  if (!h || !w) {
    return z;
  }
  auto use = [&](int r, int c, int y, int x) {
    if (y * x > z.height * z.width) {
      z.corner = {r, c};
      z.height = y;
      z.width = x;
    }
  };
  use(0, 0, 1, w);
  use(0, 0, h, 1);
  std::vector<int> hist(w, 0);
  for (int r = 1; r < h; ++r) {
    for (int c = 0; c + 1 < w; ++c) {
      bool good = (a[r][c] != a[r][c + 1]) == (a[r - 1][c] != a[r - 1][c + 1]);
      hist[c] = good ? hist[c] + 1 : 0;
    }
    std::vector<std::pair<int, int>> stack;
    for (int c = 0; c < w; ++c) {
      int left = c;
      while (!stack.empty() && stack.back().second > hist[c]) {
        auto [l, t] = stack.back();
        stack.pop_back();
        use(r - t, l, t + 1, c - l + 1);
        left = l;
      }
      if (hist[c] && (stack.empty() || stack.back().second != hist[c])) {
        stack.emplace_back(left, hist[c]);
      }
    }
  }
  auto [r, c] = z.corner;
  for (int i = 0; i < z.height; ++i) {
    z.row_flip += a[r + i][c] == a[r][c] ? '0' : '1';
  }
  for (int i = 0; i < z.width; ++i) {
    z.col_flip += a[r][c + i];
  }
  return z;
}
} // namespace eez::daily::board
