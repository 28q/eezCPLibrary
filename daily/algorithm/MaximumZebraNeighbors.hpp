// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZebraNeighbors.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumZebraNeighbors.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
inline std::pair<std::int64_t, Bits> maximum_zebra_neighbors(Bits a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (n > std::numeric_limits<int>::max() - 3) {
    throw std::length_error("flow size");
  }
  int src = n, dst = n + 1;
  eez::daily::MaxFlow f(n + 2);
  std::int64_t edges = std::int64_t(h) * std::max(0, w - 1) + std::int64_t(w) * std::max(0, h - 1);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int i = r * w + c;
      char x = a[r][c];
      if (x != '?') {
        if (x != 'W' && x != 'B') {
          throw std::invalid_argument("color");
        }
        bool one = (x == 'B') ^ ((r + c) % 2);
        if (one) {
          f.add_edge(src, i, edges + 1);
        } else {
          f.add_edge(i, dst, edges + 1);
        }
      }
      if (r) {
        f.add_edge(i - w, i, 1);
        f.add_edge(i, i - w, 1);
      }
      if (c) {
        f.add_edge(i - 1, i, 1);
        f.add_edge(i, i - 1, 1);
      }
    }
  }
  auto score = edges - f.flow(src, dst);
  auto side = f.min_cut(src);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      a[r][c] = (side[r * w + c] ^ bool((r + c) % 2)) ? 'B' : 'W';
    }
  }
  return {score, std::move(a)};
}
} // namespace eez::daily::board
