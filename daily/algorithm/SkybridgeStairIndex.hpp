// https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeStairIndex.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkybridgeStairIndex.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/KruskalForest.hpp"
namespace eez::daily::board {
class SkybridgeStairIndex {
  Matrix height;
  int h, w;
  std::vector<int> depth;
  std::vector<std::vector<int>> up, mn;

public:
  explicit SkybridgeStairIndex(Matrix a) : height(std::move(a)) {
    auto sh = detail::shape(height);
    h = sh.h;
    w = sh.w;
    int n = h * w;
    if (!n || n > 1000000) {
      throw std::invalid_argument("grid size");
    }
    std::vector<eez::daily::KruskalEdge> edges;
    for (int i = 0; i < n; ++i) {
      int r = i / w, c = i % w, v = height[r][c];
      if (v < 1) {
        throw std::invalid_argument("building height");
      }
      if (r) {
        edges.push_back({i, i - w, std::min(v, int(height[r - 1][c]))});
      }
      if (c) {
        edges.push_back({i, i - 1, std::min(v, int(height[r][c - 1]))});
      }
    }
    auto f = eez::daily::kruskal_forest(n, edges, std::greater<>{});
    std::vector<std::vector<std::pair<int, int>>> g(n);
    for (int e : f.edge_ids) {
      auto [i, j, x] = edges[e];
      g[i].push_back({j, int(x)});
      g[j].push_back({i, int(x)});
    }
    int log = std::bit_width(unsigned(n));
    up.assign(log, std::vector<int>(n));
    mn.assign(log, std::vector<int>(n, std::numeric_limits<int>::max()));
    depth.assign(n, -1);
    depth[0] = 0;
    std::vector<int> q{0};
    for (std::size_t k = 0; k < q.size(); ++k) {
      int i = q[k];
      for (auto [j, x] : g[i]) {
        if (depth[j] < 0) {
          depth[j] = depth[i] + 1;
          up[0][j] = i;
          mn[0][j] = x;
          q.push_back(j);
        }
      }
    }
    for (int k = 1; k < log; ++k) {
      for (int i = 0; i < n; ++i) {
        int p = up[k - 1][i];
        up[k][i] = up[k - 1][p];
        mn[k][i] = std::min(mn[k - 1][i], mn[k - 1][p]);
      }
    }
  }
  std::int64_t stairs(Cell a, int x, Cell b, int y) const {
    auto valid = [&](Cell c, int z) {
      return c.r >= 0 && c.r < h && c.c >= 0 && c.c < w && z > 0 && z <= height[c.r][c.c];
    };
    if (!valid(a, x) || !valid(b, y)) {
      throw std::invalid_argument("endpoint");
    }
    int i = a.r * w + a.c, j = b.r * w + b.c, level = std::min(x, y);
    if (depth[i] < depth[j]) {
      std::swap(i, j);
    }
    int delta = depth[i] - depth[j];
    for (int k = 0; delta; ++k, delta >>= 1) {
      if (delta & 1) {
        level = std::min(level, mn[k][i]);
        i = up[k][i];
      }
    }
    if (i != j) {
      for (int k = int(up.size()) - 1; k >= 0; --k) {
        if (up[k][i] != up[k][j]) {
          level = std::min({level, mn[k][i], mn[k][j]});
          i = up[k][i];
          j = up[k][j];
        }
      }
      level = std::min({level, mn[0][i], mn[0][j]});
    }
    return std::int64_t(x) + y - 2LL * level;
  }
};
} // namespace eez::daily::board
