// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBreedPasture.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBreedPasture.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PastureRegions {
  int one, two;
};
inline PastureRegions two_breed_pasture(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  std::vector<int> id(n, -1), sz, col;
  PastureRegions out{};
  for (int s = 0; s < n; ++s) {
    if (id[s] >= 0) {
      continue;
    }
    int t = static_cast<int>(sz.size()), val = a[s / w][s % w];
    std::vector<int> q{s};
    id[s] = t;
    for (std::size_t i = 0; i < q.size(); ++i) {
      int v = q[i];
      for (int d = 0; d < 4; ++d) {
        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
        if (r >= 0 && r < h && c >= 0 && c < w && id[r * w + c] < 0 && a[r][c] == val) {
          id[r * w + c] = t;
          q.push_back(r * w + c);
        }
      }
    }
    sz.push_back(static_cast<int>(q.size()));
    col.push_back(val);
    out.one = std::max(out.one, sz.back());
  }
  using E = std::pair<int, int>;
  std::map<E, std::vector<E>> groups;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int u = id[r * w + c];
      auto edge = [&](int v) {
        if (u != v) {
          groups[std::minmax(col[u], col[v])].emplace_back(u, v);
        }
      };
      if (r + 1 < h) {
        edge(id[(r + 1) * w + c]);
      }
      if (c + 1 < w) {
        edge(id[r * w + c + 1]);
      }
    }
  }
  std::vector<int> parent(sz.size(), -1), area(sz.size());
  for (auto const &[colors, edges] : groups) {
    (void)colors;
    std::vector<int> touched;
    auto activate = [&](int v) {
      if (parent[v] < 0) {
        parent[v] = v;
        area[v] = sz[v];
        touched.push_back(v);
      }
    };
    auto root = [&](int v) {
      while (v != parent[v]) {
        parent[v] = parent[parent[v]];
        v = parent[v];
      }
      return v;
    };
    for (auto [u, v] : edges) {
      activate(u);
      activate(v);
      u = root(u);
      v = root(v);
      if (u != v) {
        if (area[u] < area[v]) {
          std::swap(u, v);
        }
        parent[v] = u;
        area[u] += area[v];
        out.two = std::max(out.two, area[u]);
      }
    }
    for (int v : touched) {
      parent[v] = -1;
    }
  }
  return out;
}
} // namespace eez::daily::board
