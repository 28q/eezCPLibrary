// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicLitterRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicLitterRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
inline std::optional<std::pair<int, int>> lexicographic_litter_route(const Bits &a, Cell s,
                                                                     Cell t) {
  auto [h, w] = detail::shape(a);
  for (auto &row : a) {
    for (char x : row) {
      if (x != '.' && x != 'g' && x != '#') {
        throw std::invalid_argument("cell");
      }
    }
  }
  for (auto [r, c] : {s, t}) {
    if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] == '#') {
      throw std::invalid_argument("endpoint");
    }
  }
  using P = std::pair<int, int>;
  using Q = std::pair<P, int>;
  std::vector<P> costs(h * w), dist(h * w, P{std::numeric_limits<int>::max(), 0});
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (Cell{r, c} == s || Cell{r, c} == t) {
        continue;
      }
      auto &v = costs[r * w + c];
      if (a[r][c] == 'g') {
        v.first = 1;
      } else if (a[r][c] == '.') {
        for (int k = 0; k < 4; ++k) {
          int y = r + detail::dr[k], x = c + detail::dc[k];
          if (y >= 0 && y < h && x >= 0 && x < w && a[y][x] == 'g') {
            v.second = 1;
          }
        }
      }
    }
  }
  std::priority_queue<Q, std::vector<Q>, std::greater<Q>> q;
  int src = s.r * w + s.c, dst = t.r * w + t.c;
  dist[src] = {0, 0};
  q.push({{0, 0}, src});
  while (!q.empty()) {
    auto [v, i] = q.top();
    q.pop();
    if (v != dist[i]) {
      continue;
    }
    if (i == dst) {
      return v;
    }
    for (int d = 0; d < 4; ++d) {
      int y = i / w + detail::dr[d], x = i % w + detail::dc[d];
      if (y < 0 || y >= h || x < 0 || x >= w || a[y][x] == '#') {
        continue;
      }
      int j = y * w + x;
      P nd{v.first + costs[j].first, v.second + costs[j].second};
      if (nd < dist[j]) {
        dist[j] = nd;
        q.push({nd, j});
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
