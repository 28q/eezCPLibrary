// https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryDominoWitness.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryDominoWitness.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/BoundedFlow.hpp"
namespace eez::daily::board {
inline std::optional<std::vector<std::pair<Cell, Cell>>> mandatory_domino_witness(const Bits &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  if (n > std::numeric_limits<int>::max() - 5) {
    throw std::length_error("graph");
  }
  int src = n, dst = n + 1;
  std::vector<eez::daily::BoundedFlowEdge> e;
  struct Link {
    int i, j;
    std::size_t id;
  };
  std::vector<Link> links;
  for (int i = 0; i < n; ++i) {
    int r = i / w, c = i % w;
    char x = a[r][c];
    if (x == '1') {
      continue;
    }
    if (x != '?' && x != '2') {
      throw std::invalid_argument("tile");
    }
    if ((r + c) % 2) {
      e.push_back({i, dst, x == '2', 1});
    } else {
      e.push_back({src, i, x == '2', 1});
      for (int k = 0; k < 4; ++k) {
        int y = r + detail::dr[k], z = c + detail::dc[k];
        if (y >= 0 && y < h && z >= 0 && z < w && a[y][z] != '1') {
          int j = y * w + z;
          links.push_back({i, j, e.size()});
          e.push_back({i, j, 0, 1});
        }
      }
    }
  }
  e.push_back({dst, src, 0, n / 2});
  auto flow = eez::daily::bounded_circulation(n + 2, e);
  if (!flow) {
    return std::nullopt;
  }
  std::vector<std::pair<Cell, Cell>> out;
  for (auto l : links) {
    if ((*flow)[l.id]) {
      out.push_back({{l.i / w, l.i % w}, {l.j / w, l.j % w}});
    }
  }
  return out;
}
} // namespace eez::daily::board
