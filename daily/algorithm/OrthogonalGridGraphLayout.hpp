// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalGridGraphLayout.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalGridGraphLayout.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
inline std::optional<Matrix>
orthogonal_grid_graph_layout(int n, const std::vector<std::pair<int, int>> &edges) {
  if (n < 1) {
    throw std::invalid_argument("vertex count");
  }
  std::vector<std::vector<int>> adj(n);
  std::set<std::pair<int, int>> unique;
  for (auto [u, v] : edges) {
    if (u < 0 || v < 0 || u >= n || v >= n || u == v) {
      return {};
    }
    if (u > v) {
      std::swap(u, v);
    }
    if (!unique.emplace(u, v).second) {
      return {};
    }
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  if (n == 1) {
    return Matrix{{0}};
  }
  int a = 0;
  for (int i = 0; i < n; ++i) {
    if (adj[i].empty() || adj[i].size() > 4) {
      return {};
    }
    if (adj[i].size() < adj[a].size()) {
      a = i;
    }
  }
  auto bfs = [&](int s) {
    std::vector<int> d(n, -1), q{s};
    d[s] = 0;
    for (std::size_t t = 0; t < q.size(); ++t) {
      for (int x : adj[q[t]]) {
        if (d[x] < 0) {
          d[x] = d[q[t]] + 1;
          q.push_back(x);
        }
      }
    }
    return d;
  };
  auto d = bfs(a);
  if (std::find(d.begin(), d.end(), -1) != d.end()) {
    return {};
  }
  int w = 1;
  std::vector<int> e;
  if (adj[a].size() != 1) {
    if (adj[a].size() != 2) {
      return {};
    }
    int b = -1;
    for (int i = 0; i < n; ++i) {
      if (i != a && adj[i].size() == 2 && (b < 0 || d[i] < d[b])) {
        b = i;
      }
    }
    if (b < 0) {
      return {};
    }
    w = d[b] + 1;
    e = bfs(b);
  }
  if (n % w) {
    return {};
  }
  int h = n / w;
  if (std::int64_t(h) * (w - 1) + std::int64_t(w) * (h - 1) != std::int64_t(edges.size())) {
    return {};
  }
  Matrix layout(h, std::vector<int>(w, -1));
  std::vector<Cell> pt(n);
  for (int i = 0; i < n; ++i) {
    std::int64_t u = w == 1 ? 2LL * d[i] : std::int64_t(d[i]) + e[i] - (w - 1);
    if (u < 0 || u % 2) {
      return {};
    }
    int r = int(u / 2), c = d[i] - r;
    if (r >= h || c < 0 || c >= w || layout[r][c] >= 0) {
      return {};
    }
    layout[r][c] = i;
    pt[i] = {r, c};
  }
  for (auto [i, j] : edges) {
    if (std::abs(pt[i].r - pt[j].r) + std::abs(pt[i].c - pt[j].c) != 1) {
      return {};
    }
  }
  return layout;
}
} // namespace eez::daily::board
