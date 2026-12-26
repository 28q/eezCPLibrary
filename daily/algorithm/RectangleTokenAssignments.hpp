// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleTokenAssignments.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleTokenAssignments.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
inline std::vector<std::optional<Cell>>
rectangle_token_assignments(int h, int w, const std::vector<std::array<int, 4>> &rect) {
  if (h < 0 || w < 0 ||
      rect.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2) ||
      std::int64_t(h) + w + 2 * std::int64_t(rect.size()) + 2 >= std::numeric_limits<int>::max()) {
    throw std::invalid_argument("dimensions");
  }
  int K = rect.size(), base = h + w, src = base + 2 * K, dst = src + 1;
  eez::daily::MaxFlow f(dst + 1);
  for (int i = 0; i < h; ++i) {
    f.add_edge(src, i, 1);
  }
  for (int i = 0; i < w; ++i) {
    f.add_edge(h + i, dst, 1);
  }
  struct Ref {
    int pos;
    std::size_t edge;
  };
  std::vector<std::vector<Ref>> rows(K), cols(K);
  for (int j = 0; j < K; ++j) {
    auto [t, l, b, r] = rect[j];
    if (t < 0 || t > b || b > h || l < 0 || l > r || r > w) {
      throw std::invalid_argument("rectangle");
    }
    int in = base + 2 * j;
    f.add_edge(in, in + 1, 1);
    for (int i = t; i < b; ++i) {
      rows[j].push_back({i, f.add_edge(i, in, 1)});
    }
    for (int c = l; c < r; ++c) {
      cols[j].push_back({c, f.add_edge(in + 1, h + c, 1)});
    }
  }
  f.flow(src, dst);
  std::vector<std::optional<Cell>> a(K);
  for (int j = 0; j < K; ++j) {
    int r = -1, c = -1;
    for (auto e : rows[j]) {
      if (f.edge(e.edge).flow) {
        r = e.pos;
      }
    }
    for (auto e : cols[j]) {
      if (f.edge(e.edge).flow) {
        c = e.pos;
      }
    }
    if (r >= 0 && c >= 0) {
      a[j] = Cell{r, c};
    }
  }
  return a;
}
} // namespace eez::daily::board
