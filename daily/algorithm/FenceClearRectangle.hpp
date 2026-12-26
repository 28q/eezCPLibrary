// https://28q.github.io/eezCPLibrary/daily/algorithm/FenceClearRectangle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceClearRectangle.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ClearFence {
  int area;
  Cell upper_left, lower_right;
};
inline std::optional<ClearFence> fence_clear_rectangle(const Bits &g) {
  auto [h, w] = detail::bits(g);
  if (!h || !w) {
    return std::nullopt;
  }
  bool transpose = h > w;
  int n = std::min(h, w), m = std::max(h, w);
  auto value = [&](int r, int c) { return transpose ? g[c][r] : g[r][c]; };
  auto point = [&](int r, int c) { return transpose ? Cell{c, r} : Cell{r, c}; };
  std::optional<ClearFence> best;
  for (int t = 0; t < n; ++t) {
    std::vector<bool> edge(m, true);
    for (int b = t; b < n; ++b) {
      int first = -1;
      for (int j = 0; j < m; ++j) {
        edge[j] = edge[j] && value(b, j) == '0';
        if (value(t, j) == '1' || value(b, j) == '1') {
          first = -1;
          continue;
        }
        if (!edge[j]) {
          continue;
        }
        if (first < 0) {
          first = j;
        }
        int area = (b - t + 1) * (j - first + 1);
        if (!best || area > best->area) {
          best = ClearFence{area, point(t, first), point(b, j)};
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
