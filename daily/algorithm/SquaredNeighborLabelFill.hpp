// https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredNeighborLabelFill.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquaredNeighborLabelFill.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
inline std::pair<std::int64_t, Matrix> squared_neighbor_label_fill(Matrix a, int k) {
  auto [h, w] = detail::shape(a);
  if (k < 1 || k > 32 || std::int64_t(h) * w * k + 2 >= std::numeric_limits<int>::max()) {
    throw std::invalid_argument("size or labels");
  }
  int S = h * w, l = k - 1, src = S * l, dst = src + 1;
  using L = std::int64_t;
  L inf = 2 * L(S) * l * l + 1;
  eez::daily::MaxFlow f(dst + 1);
  for (int i = 0; i < S; ++i) {
    int r = i / w, c = i % w, v = a[r][c];
    if (v < 0 || v > k) {
      throw std::invalid_argument("label");
    }
    for (int t = 0; t < l; ++t) {
      int p = i * l + t;
      if (t) {
        f.add_edge(p, p - 1, inf);
      }
      if (v) {
        if (v > t + 1) {
          f.add_edge(src, p, inf);
        } else {
          f.add_edge(p, dst, inf);
        }
      }
      for (int j : {c ? i - 1 : -1, r ? i - w : -1}) {
        if (j >= 0) {
          f.add_edge(p, j * l + t, 1);
          f.add_edge(j * l + t, p, 1);
          for (int s = 0; s < t; ++s) {
            f.add_edge(p, j * l + s, 2);
            f.add_edge(j * l + t, i * l + s, 2);
          }
        }
      }
    }
  }
  L best = f.flow(src, dst);
  auto side = f.min_cut(src);
  for (int i = 0; i < S; ++i) {
    int v = 1;
    for (int t = 0; t < l; ++t) {
      v += side[i * l + t];
    }
    a[i / w][i % w] = v;
  }
  return {best, std::move(a)};
}
} // namespace eez::daily::board
