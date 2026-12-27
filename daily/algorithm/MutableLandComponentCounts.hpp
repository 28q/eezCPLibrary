// https://28q.github.io/eezCPLibrary/daily/algorithm/MutableLandComponentCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MutableLandComponentCounts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct LandWrite {
  Cell where;
  bool land;
};
inline std::vector<int> mutable_land_component_counts(const Bits &b,
                                                      const std::vector<LandWrite> &writes) {
  auto [h, w] = detail::bits(b);
  int n = h * w;
  if (n > 1000000 || writes.size() > 1000000) {
    throw std::length_error("history size");
  }
  int Q = writes.size(), K = 1;
  while (K < Q + 1) {
    K *= 2;
  }
  using E = std::pair<int, int>;
  std::vector<std::vector<E>> seg(2 * K);
  std::vector<int> start(2 * n, -1), land(Q + 1), ans(Q + 1), par(n, -1);
  std::vector<bool> on(n);
  for (int i = 0; i < n; ++i) {
    on[i] = b[i / w][i % w] == '1';
    land[0] += on[i];
  }
  auto edge = [&](int id) {
    int i = id / 2;
    return E{i, i + (id % 2 ? w : 1)};
  };
  auto valid = [&](int id) {
    int i = id / 2;
    return id % 2 ? i / w + 1 < h : i % w + 1 < w;
  };
  for (int e = 0; e < 2 * n; ++e) {
    if (valid(e)) {
      auto [i, j] = edge(e);
      if (on[i] && on[j]) {
        start[e] = 0;
      }
    }
  }
  auto close = [&](int e, int v) {
    int l = start[e] + K, r = v + K;
    auto p = edge(e);
    while (l < r) {
      if (l % 2) {
        seg[l++].push_back(p);
      }
      if (r % 2) {
        seg[--r].push_back(p);
      }
      l /= 2;
      r /= 2;
    }
    start[e] = -1;
  };
  for (int t = 1; t <= Q; ++t) {
    auto [p, x] = writes[t - 1];
    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w) {
      throw std::out_of_range("land");
    }
    int i = p.r * w + p.c;
    land[t] = land[t - 1];
    if (on[i] == x) {
      continue;
    }
    land[t] += x ? 1 : -1;
    on[i] = x;
    int ids[4] = {p.c ? 2 * (i - 1) : -1, p.r ? 2 * (i - w) + 1 : -1, p.c + 1 < w ? 2 * i : -1,
                  p.r + 1 < h ? 2 * i + 1 : -1};
    for (int e : ids) {
      if (e >= 0) {
        auto [u, v] = edge(e);
        if (on[u] && on[v]) {
          start[e] = t;
        } else if (start[e] >= 0) {
          close(e, t);
        }
      }
    }
  }
  for (int e = 0; e < 2 * n; ++e) {
    if (start[e] >= 0) {
      close(e, Q + 1);
    }
  }
  std::vector<std::array<int, 3>> undo;
  auto root = [&](int i) {
    while (par[i] >= 0) {
      i = par[i];
    }
    return i;
  };
  auto dfs = [&](auto &&self, int q) -> void {
    auto sz = undo.size();
    for (auto [i, j] : seg[q]) {
      int u = root(i), v = root(j);
      if (u == v) {
        continue;
      }
      if (par[u] > par[v]) {
        std::swap(u, v);
      }
      undo.push_back({u, v, par[v]});
      par[u] += par[v];
      par[v] = u;
    }
    if (q < K) {
      self(self, 2 * q);
      self(self, 2 * q + 1);
    } else if (q - K <= Q) {
      ans[q - K] = land[q - K] - int(undo.size());
    }
    while (undo.size() > sz) {
      auto [u, v, old] = undo.back();
      undo.pop_back();
      par[u] -= old;
      par[v] = old;
    }
  };
  dfs(dfs, 1);
  return ans;
}
} // namespace eez::daily::board
