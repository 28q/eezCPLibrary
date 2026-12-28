// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityColorFlood.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityColorFlood.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FloodSource {
  Cell at;
  int color;
};
struct ColorFloodProfile {
  Matrix color, time;
};
inline ColorFloodProfile priority_color_flood(int h, int w, std::vector<FloodSource> s) {
  if (h < 0 || w < 0 || std::int64_t(h) * w >= std::numeric_limits<int>::max()) {
    throw std::invalid_argument("size");
  }
  ColorFloodProfile z{Matrix(h, std::vector<int>(w)), Matrix(h, std::vector<int>(w, -1))};
  std::sort(s.begin(), s.end(), [](auto a, auto b) { return a.color > b.color; });
  std::vector<int> q;
  for (auto v : s) {
    auto p = v.at;
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::out_of_range("source");
    }
    if (z.time[p.r][p.c] < 0) {
      z.time[p.r][p.c] = 0;
      z.color[p.r][p.c] = v.color;
      q.push_back(p.r * w + p.c);
    }
  }
  for (std::size_t j = 0; j < q.size(); ++j) {
    int r = q[j] / w, c = q[j] % w;
    for (int d = 0; d < 4; ++d) {
      int i = r + detail::dr[d], k = c + detail::dc[d];
      if (i >= 0 && i < h && k >= 0 && k < w && z.time[i][k] < 0) {
        z.time[i][k] = z.time[r][c] + 1;
        z.color[i][k] = z.color[r][c];
        q.push_back(i * w + k);
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
