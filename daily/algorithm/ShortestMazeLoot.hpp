// https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestMazeLoot.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestMazeLoot.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MazeLootPath {
  int steps;
  std::int64_t reward;
  std::vector<Cell> path;
};
inline std::optional<MazeLootPath> shortest_maze_loot(const Matrix &a, Cell start, Cell goal) {
  auto [h, w] = detail::shape(a);
  auto id = [&](Cell p) {
    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w) {
      throw std::invalid_argument("point");
    }
    return p.r * w + p.c;
  };
  int s = id(start), g = id(goal);
  for (auto &row : a) {
    for (int x : row) {
      if (x < -1) {
        throw std::invalid_argument("reward");
      }
    }
  }
  if (a[start.r][start.c] < 0 || a[goal.r][goal.c] < 0) {
    return {};
  }
  std::vector<int> dist(h * w, -1), prev(h * w, -1), order{s};
  std::vector<std::int64_t> best(h * w, -1);
  dist[s] = 0;
  best[s] = a[start.r][start.c];
  for (std::size_t t = 0; t < order.size(); ++t) {
    int i = order[t], r = i / w, c = i % w;
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y < 0 || x < 0 || y >= h || x >= w || a[y][x] < 0) {
        continue;
      }
      int j = y * w + x;
      if (dist[j] < 0) {
        dist[j] = dist[i] + 1;
        order.push_back(j);
      }
      if (dist[j] == dist[i] + 1 && best[j] < best[i] + a[y][x]) {
        best[j] = best[i] + a[y][x];
        prev[j] = i;
      }
    }
  }
  if (dist[g] < 0) {
    return {};
  }
  MazeLootPath p{dist[g], best[g], {}};
  for (int i = g; i != -1; i = prev[i]) {
    p.path.push_back({i / w, i % w});
  }
  std::reverse(p.path.begin(), p.path.end());
  return p;
}
} // namespace eez::daily::board
