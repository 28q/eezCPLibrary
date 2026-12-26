// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeGridCycle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeGridCycle.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> monochrome_grid_cycle(const Bits &g) {
  auto [h, w] = detail::shape(g);
  int n = h * w;
  std::vector<int> parent(n, -1), depth(n);
  for (int source = 0; source < n; ++source) {
    if (parent[source] < 0) {
      std::queue<int> q;
      parent[source] = source;
      q.push(source);
      while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int d = 0; d < 4; ++d) {
          int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
          if (r < 0 || r >= h || c < 0 || c >= w || g[r][c] != g[v / w][v % w]) {
            continue;
          }
          int u = r * w + c;
          if (parent[u] < 0) {
            parent[u] = v;
            depth[u] = depth[v] + 1;
            q.push(u);
            continue;
          }
          if (parent[v] == u || parent[u] == v) {
            continue;
          }
          std::vector<Cell> a, b;
          auto append = [&](auto &path, int x) { path.push_back({x / w, x % w}); };
          int x = v, y = u;
          while (x != y) {
            if (depth[x] >= depth[y]) {
              append(a, x);
              x = parent[x];
            } else {
              append(b, y);
              y = parent[y];
            }
          }
          append(a, x);
          a.insert(a.end(), b.rbegin(), b.rend());
          append(a, v);
          return a;
        }
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
