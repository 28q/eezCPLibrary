// https://28q.github.io/eezCPLibrary/daily/algorithm/DownwardCascadeSelection.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownwardCascadeSelection.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
inline std::pair<int, Bits> downward_cascade_selection(const Bits &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (n > std::numeric_limits<int>::max() - 3) {
    throw std::length_error("graph");
  }
  int src = n, dst = n + 1, positive = 0;
  eez::daily::MaxFlow f(n + 2);
  for (int i = 0; i < n; ++i) {
    int r = i / w, c = i % w;
    char x = a[r][c];
    if (x == '#') {
      continue;
    }
    if (x == '+') {
      f.add_edge(src, i, 1);
      ++positive;
    } else if (x == '-') {
      f.add_edge(i, dst, 1);
    } else {
      throw std::invalid_argument("cell");
    }
    for (int j : {r ? i - w : -1, c ? i - 1 : -1, c + 1 < w ? i + 1 : -1}) {
      if (j >= 0 && a[j / w][j % w] != '#') {
        f.add_edge(i, j, std::int64_t(n) + 1);
      }
    }
  }
  int best = positive - int(f.flow(src, dst));
  auto side = f.min_cut(src);
  Bits mark(h, std::string(w, '0'));
  for (int i = 0; i < n; ++i) {
    if (a[i / w][i % w] != '#' && side[i]) {
      mark[i / w][i % w] = '1';
    }
  }
  return {best, std::move(mark)};
}
} // namespace eez::daily::board
