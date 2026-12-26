// https://28q.github.io/eezCPLibrary/daily/algorithm/SkiWaypointThreshold.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkiWaypointThreshold.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <tuple>
namespace eez::daily::board {
inline std::int64_t ski_waypoint_threshold(const Matrix &a, const std::vector<Cell> &points) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  std::vector<int> count(n), parent(n, -1);
  int target = 0;
  for (auto [r, c] : points) {
    if (r < 0 || r >= h || c < 0 || c >= w) {
      throw std::invalid_argument("waypoint");
    }
    int v = r * w + c;
    if (!count[v]) {
      count[v] = 1;
      ++target;
    }
  }
  if (target <= 1) {
    return 0;
  }
  using E = std::tuple<std::int64_t, int, int>;
  std::vector<E> edges;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int v = i * w + j;
      for (int d : {1, 2}) {
        int r = i + detail::dr[d], c = j + detail::dc[d];
        if (r < h && c < w) {
          edges.push_back({std::abs(std::int64_t(a[i][j]) - a[r][c]), v, r * w + c});
        }
      }
    }
  }
  std::sort(edges.begin(), edges.end());
  auto root = [&](int v) {
    while (parent[v] >= 0) {
      if (parent[parent[v]] >= 0) {
        parent[v] = parent[parent[v]];
      }
      v = parent[v];
    }
    return v;
  };
  for (auto [delta, s, t] : edges) {
    int x = root(s), y = root(t);
    if (x == y) {
      continue;
    }
    if (parent[x] > parent[y]) {
      std::swap(x, y);
    }
    parent[x] += parent[y];
    parent[y] = x;
    count[x] += count[y];
    if (count[x] == target) {
      return delta;
    }
  }
  throw std::logic_error("rectangular lattice must connect");
}
} // namespace eez::daily::board
