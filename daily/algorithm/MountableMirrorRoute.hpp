// https://28q.github.io/eezCPLibrary/daily/algorithm/MountableMirrorRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MountableMirrorRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> mountable_mirror_route(const Bits &g, Cell s, Cell t) {
  auto [h, w] = detail::shape(g);
  auto valid = [&](Cell p) {
    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && g[p.r][p.c] != '#';
  };
  if (!valid(s) || !valid(t)) {
    throw std::invalid_argument("endpoints");
  }
  if (h * w > (std::numeric_limits<int>::max() - 1) / 2) {
    throw std::length_error("segment count");
  }
  int n = h * w, segs = 0;
  std::vector<int> hs(n, -1), vs(n, -1);
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (g[i][j] != '#') {
        int v = i * w + j;
        if (g[i][j] != '!' && g[i][j] != '.') {
          throw std::invalid_argument("room");
        }
        hs[v] = j && hs[v - 1] >= 0 ? hs[v - 1] : segs++;
        vs[v] = i && vs[v - w] >= 0 ? vs[v - w] : segs++;
      }
    }
  }
  std::vector<std::vector<std::pair<int, Cell>>> adj(segs);
  for (int v = 0; v < n; ++v) {
    if (g[v / w][v % w] == '!') {
      Cell p{v / w, v % w};
      adj[hs[v]].push_back({vs[v], p});
      adj[vs[v]].push_back({hs[v], p});
    }
  }
  std::vector<int> parent(segs, -1);
  std::vector<Cell> hinge(segs);
  std::queue<int> q;
  int from = s.r * w + s.c, to = t.r * w + t.c;
  for (int v : {hs[from], vs[from]}) {
    parent[v] = v;
    q.push(v);
  }
  while (!q.empty()) {
    int v = q.front();
    q.pop();
    if (v == hs[to] || v == vs[to]) {
      std::vector<Cell> mirrors;
      while (parent[v] != v) {
        mirrors.push_back(hinge[v]);
        v = parent[v];
      }
      std::reverse(mirrors.begin(), mirrors.end());
      return mirrors;
    }
    for (auto [u, p] : adj[v]) {
      if (parent[u] < 0) {
        parent[u] = v;
        hinge[u] = p;
        q.push(u);
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
