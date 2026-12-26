// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxClearanceGridRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxClearanceGridRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ClearanceRoute {
  int clearance;
  std::vector<Cell> path;
};
inline ClearanceRoute max_clearance_grid_route(const Bits &g) {
  auto [h, w] = detail::bits(g);
  int n = h * w;
  std::vector<int> danger(n, -1);
  std::queue<int> q;
  auto each = [&](int v, auto &&f) {
    for (int k = 0; k < 4; ++k) {
      int r = v / w + detail::dr[k], c = v % w + detail::dc[k];
      if (r >= 0 && r < h && c >= 0 && c < w) {
        f(r * w + c);
      }
    }
  };
  for (int v = 0; v < n; ++v) {
    if (g[v / w][v % w] == '1') {
      danger[v] = 0;
      q.push(v);
    }
  }
  if (q.empty()) {
    throw std::invalid_argument("no danger cells");
  }
  while (!q.empty()) {
    int v = q.front();
    q.pop();
    each(v, [&](int u) {
      if (danger[u] < 0) {
        danger[u] = danger[v] + 1;
        q.push(u);
      }
    });
  }
  std::vector<int> best(n, -1);
  std::priority_queue<std::pair<int, int>> active;
  best[0] = danger[0];
  active.push({best[0], 0});
  while (!active.empty()) {
    auto [val, v] = active.top();
    active.pop();
    if (val != best[v]) {
      continue;
    }
    if (v == n - 1) {
      break;
    }
    each(v, [&](int u) {
      int k = std::min(val, danger[u]);
      if (k > best[u]) {
        best[u] = k;
        active.push({k, u});
      }
    });
  }
  std::vector<int> parent(n, -1);
  q.push(0);
  parent[0] = 0;
  while (parent[n - 1] < 0) {
    int v = q.front();
    q.pop();
    each(v, [&](int u) {
      if (parent[u] < 0 && danger[u] >= best[n - 1]) {
        parent[u] = v;
        q.push(u);
      }
    });
  }
  ClearanceRoute out{best[n - 1], {}};
  for (int v = n - 1;; v = parent[v]) {
    out.path.push_back({v / w, v % w});
    if (!v) {
      break;
    }
  }
  std::reverse(out.path.begin(), out.path.end());
  return out;
}
} // namespace eez::daily::board
