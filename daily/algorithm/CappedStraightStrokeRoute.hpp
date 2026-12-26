// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedStraightStrokeRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedStraightStrokeRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
inline std::optional<std::vector<Cell>> capped_straight_stroke_route(const Bits &g, Cell s, Cell t,
                                                                     int k) {
  auto [h, w] = detail::shape(g);
  auto ok = [&](Cell p) {
    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && g[p.r][p.c] == '.';
  };
  if (!ok(s) || !ok(t) || k <= 0) {
    throw std::invalid_argument("endpoint or stroke");
  }
  int n = h * w;
  std::vector<int> left(n), right(n), up(n), down(n), parent(n, -1);
  std::vector<std::set<int>> rows(h), cols(w);
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (g[i][j] == '#') {
        continue;
      }
      if (g[i][j] != '.') {
        throw std::invalid_argument("terrain");
      }
      int v = i * w + j;
      left[v] = j && g[i][j - 1] == '.' ? left[v - 1] : j;
      up[v] = i && g[i - 1][j] == '.' ? up[v - w] : i;
      rows[i].insert(j);
      cols[j].insert(i);
    }
  }
  for (int i = h - 1; i >= 0; --i) {
    for (int j = w - 1; j >= 0; --j) {
      if (g[i][j] == '.') {
        int v = i * w + j;
        right[v] = j + 1 < w && g[i][j + 1] == '.' ? right[v + 1] : j;
        down[v] = i + 1 < h && g[i + 1][j] == '.' ? down[v + w] : i;
      }
    }
  }
  std::queue<int> q;
  auto discover = [&](int r, int c, int from) {
    int v = r * w + c;
    parent[v] = from;
    q.push(v);
    rows[r].erase(c);
    cols[c].erase(r);
  };
  int from = s.r * w + s.c, to = t.r * w + t.c;
  discover(s.r, s.c, from);
  while (parent[to] < 0 && !q.empty()) {
    int v = q.front();
    q.pop();
    int i = v / w, j = v % w;
    auto row = rows[i].lower_bound(std::max(left[v], j - k)),
         col = cols[j].lower_bound(std::max(up[v], i - k));
    while (row != rows[i].end() && *row <= right[v] && std::int64_t(*row) <= std::int64_t(j) + k) {
      int c = *row++;
      discover(i, c, v);
    }
    while (col != cols[j].end() && *col <= down[v] && std::int64_t(*col) <= std::int64_t(i) + k) {
      int r = *col++;
      discover(r, j, v);
    }
  }
  if (parent[to] < 0) {
    return std::nullopt;
  }
  std::vector<Cell> path;
  for (int v = to;; v = parent[v]) {
    path.push_back({v / w, v % w});
    if (v == from) {
      break;
    }
  }
  std::reverse(path.begin(), path.end());
  return path;
}
} // namespace eez::daily::board
