// https://28q.github.io/eezCPLibrary/daily/algorithm/RecedingCavePaddling.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecedingCavePaddling.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> receding_cave_paddling(int initial, const Matrix &ceil,
                                                          const Matrix &floor) {
  auto s = detail::shape(ceil);
  if (detail::shape(floor) != s || !s.h || !s.w || initial < 0) {
    throw std::invalid_argument("cave");
  }
  auto [h, w] = s;
  using I = std::int64_t;
  for (int i = 0; i < h * w; ++i) {
    if (floor[i / w][i % w] < 0 || ceil[i / w][i % w] < floor[i / w][i % w]) {
      throw std::invalid_argument("floor");
    }
  }
  if (I(ceil[0][0]) - std::max(initial, floor[0][0]) < 50) {
    throw std::invalid_argument("unsafe start");
  }
  using P = std::pair<I, int>;
  std::priority_queue<P, std::vector<P>, std::greater<P>> q;
  std::vector<I> dist(h * w, INT64_MAX);
  dist[0] = 0;
  q.emplace(0, 0);
  while (!q.empty()) {
    auto [t, i] = q.top();
    q.pop();
    if (t != dist[i]) {
      continue;
    }
    if (i == h * w - 1) {
      return t;
    }
    int r = i / w, c = i % w;
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y < 0 || x < 0 || y >= h || x >= w ||
          I(std::min(ceil[r][c], ceil[y][x])) - std::max(floor[r][c], floor[y][x]) < 50) {
        continue;
      }
      I depart = std::max(t, I(initial) - ceil[y][x] + 50), arrive = depart;
      if (depart != 0) {
        arrive += (I(initial) - depart - floor[r][c] >= 20 ? 10 : 100);
      }
      int j = y * w + x;
      if (arrive < dist[j]) {
        dist[j] = arrive;
        q.emplace(arrive, j);
      }
    }
  }
  return {};
}
} // namespace eez::daily::board
