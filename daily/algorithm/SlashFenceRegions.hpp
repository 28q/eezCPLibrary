// https://28q.github.io/eezCPLibrary/daily/algorithm/SlashFenceRegions.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlashFenceRegions.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int slash_fence_regions(const Bits &g) {
  auto [h, w] = detail::shape(g);
  if (!h || !w || h * w > std::numeric_limits<int>::max() / 4) {
    throw std::invalid_argument("dimensions");
  }
  int count = 4 * h * w;
  std::vector<int> parent(count, -1);
  auto root = [&](int a) {
    while (parent[a] >= 0) {
      if (parent[parent[a]] >= 0) {
        parent[a] = parent[parent[a]];
      }
      a = parent[a];
    }
    return a;
  };
  auto link = [&](int a, int b) {
    a = root(a);
    b = root(b);
    if (a == b) {
      return;
    }
    if (parent[a] > parent[b]) {
      std::swap(a, b);
    }
    parent[a] += parent[b];
    parent[b] = a;
    --count;
  };
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int x = 4 * (i * w + j);
      char ch = g[i][j];
      if (ch != ' ' && ch != '/' && ch != '\\') {
        throw std::invalid_argument("fence");
      }
      if (ch != '/') {
        link(x, x + 1);
        link(x + 2, x + 3);
      }
      if (ch != '\\') {
        link(x, x + 3);
        link(x + 1, x + 2);
      }
      if (i) {
        link(x, x - 4 * w + 2);
      }
      if (j) {
        link(x + 3, x - 4 + 1);
      }
    }
  }
  return count;
}
} // namespace eez::daily::board
