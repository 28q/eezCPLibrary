// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowSlopeHikingTrail.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowSlopeHikingTrail.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
namespace eez::daily::board {
inline std::optional<int> arrow_slope_hiking_trail(const std::vector<std::string> &a, Cell s,
                                                   Cell t, int cap = 24) {
  auto [h, w] = detail::shape(a);
  auto inside = [&](int r, int c) { return r >= 0 && c >= 0 && r < h && c < w && a[r][c] != '#'; };
  if (!inside(s.r, s.c) || !inside(t.r, t.c) || cap < 1 || cap > 30) {
    throw std::invalid_argument("trail endpoints");
  }
  for (auto &r : a) {
    if (r.find_first_not_of("#.^>v<") != std::string::npos) {
      throw std::invalid_argument("slope");
    }
  }
  if (s == t) {
    return 0;
  }
  int n = h * w, src = s.r * w + s.c, end = t.r * w + t.c;
  std::vector<std::vector<std::pair<int, int>>> adj(n);
  std::vector<int> id(n, -1), verts;
  for (int i = 0; i < n; ++i) {
    if (a[i / w][i % w] != '#') {
      for (int d = 0; d < 4; ++d) {
        int y = i / w + detail::dr[d], x = i % w + detail::dc[d];
        if (inside(y, x)) {
          adj[i].emplace_back(y * w + x, d);
        }
      }
      if (i == src || i == end || adj[i].size() != 2) {
        id[i] = verts.size();
        verts.push_back(i);
      }
    }
  }
  if (int(verts.size()) > cap) {
    throw std::length_error("junction budget");
  }
  std::vector<std::vector<std::pair<int, int>>> g(verts.size());
  auto can = [&](int i, int d) {
    char ch = a[i / w][i % w];
    return ch == '.' || ch == std::string_view("^>v<")[d];
  };
  for (auto u : verts) {
    for (auto [v, k] : adj[u]) {
      if (!can(u, k)) {
        continue;
      }
      int prev = u, at = v, len = 1;
      bool ok = true;
      while (id[at] < 0) {
        auto [next, d] = adj[at][0].first == prev ? adj[at][1] : adj[at][0];
        if (!can(at, d)) {
          ok = false;
          break;
        }
        prev = at;
        at = next;
        ++len;
      }
      if (ok && at != u) {
        g[id[u]].emplace_back(id[at], len);
      }
    }
  }
  std::map<std::pair<unsigned, int>, int> memo;
  auto solve = [&](auto &&self, unsigned mask, int v) -> int {
    if (v == id[end]) {
      return 0;
    }
    auto key = std::pair{mask, v};
    if (auto it = memo.find(key); it != memo.end()) {
      return it->second;
    }
    int best = -1;
    for (auto [u, c] : g[v]) {
      if (!(mask >> u & 1U)) {
        int rest = self(self, mask | (1U << u), u);
        if (rest >= 0) {
          best = std::max(best, c + rest);
        }
      }
    }
    memo.emplace(key, best);
    return best;
  };
  int v = solve(solve, 1U << id[src], id[src]);
  if (v < 0) {
    return {};
  }
  return v;
}
} // namespace eez::daily::board
