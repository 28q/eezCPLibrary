// https://28q.github.io/eezCPLibrary/daily/algorithm/RookStoneCut.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RookStoneCut.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
inline std::optional<std::vector<Cell>> rook_stone_cut(const Bits &g) {
  auto [h, w] = detail::shape(g);
  if (std::int64_t(h) + w > std::numeric_limits<int>::max() - 3) {
    throw std::length_error("flow index");
  }
  Cell s{-1, -1}, t = s;
  std::vector<Cell> cells;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char v = g[r][c];
      if (v == 'o') {
        cells.push_back({r, c});
      } else if (v == 'S' || v == 'T') {
        Cell &p = v == 'S' ? s : t;
        if (p.r != -1) {
          throw std::invalid_argument("repeated marker");
        }
        p = {r, c};
      } else if (v != '.') {
        throw std::invalid_argument("cell");
      }
    }
  }
  if (s.r < 0 || t.r < 0) {
    throw std::invalid_argument("missing marker");
  }
  if (s.r == t.r || s.c == t.c) {
    return std::nullopt;
  }
  int source = h + w, sink = source + 1;
  eez::daily::MaxFlow f(sink + 1);
  long long inf = static_cast<long long>(cells.size()) + 1;
  for (auto p : cells) {
    f.add_edge(p.r, h + p.c, 1);
    f.add_edge(h + p.c, p.r, 1);
  }
  f.add_edge(source, s.r, inf);
  f.add_edge(source, h + s.c, inf);
  f.add_edge(t.r, sink, inf);
  f.add_edge(h + t.c, sink, inf);
  f.flow(source, sink);
  auto side = f.min_cut(source);
  std::vector<Cell> result;
  for (auto p : cells) {
    if (side[p.r] != side[h + p.c]) {
      result.push_back(p);
    }
  }
  return result;
}
} // namespace eez::daily::board
