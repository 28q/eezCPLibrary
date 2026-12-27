// https://28q.github.io/eezCPLibrary/daily/algorithm/StraightArchipelagoSpanning.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightArchipelagoSpanning.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/KruskalForest.hpp"
namespace eez::daily::board {
struct ArchipelagoPlan {
  std::int64_t length;
  std::vector<std::pair<Cell, Cell>> bridges;
};
inline std::optional<ArchipelagoPlan> straight_archipelago_spanning(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int n = h * w, islands = 0;
  std::vector<int> lab(n, -1), q;
  for (int s = 0; s < n; ++s) {
    if (a[s / w][s % w] == '1' && lab[s] < 0) {
      q.assign(1, s);
      lab[s] = islands;
      for (std::size_t k = 0; k < q.size(); ++k) {
        int i = q[k];
        for (int d = 0; d < 4; ++d) {
          int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
          if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '1' && lab[r * w + c] < 0) {
            lab[r * w + c] = islands;
            q.push_back(r * w + c);
          }
        }
      }
      ++islands;
    }
  }
  ArchipelagoPlan out{0, {}};
  if (islands <= 1) {
    return out;
  }
  std::vector<eez::daily::KruskalEdge> e;
  std::vector<std::pair<Cell, Cell>> witness;
  auto line = [&](int start, int step, int len) {
    int prev = -1;
    for (int j = 0; j < len; ++j) {
      int i = start + j * step;
      if (lab[i] < 0) {
        continue;
      }
      if (prev >= 0 && j - prev >= 3) {
        int p = start + prev * step;
        if (lab[p] != lab[i]) {
          e.push_back({lab[p], lab[i], j - prev - 1});
          witness.push_back({{p / w, p % w}, {i / w, i % w}});
        }
      }
      prev = j;
    }
  };
  for (int r = 0; r < h; ++r) {
    line(r * w, 1, w);
  }
  for (int c = 0; c < w; ++c) {
    line(c, w, h);
  }
  auto forest = eez::daily::kruskal_forest(islands, e);
  if (forest.components != 1) {
    return std::nullopt;
  }
  for (int x : forest.edge_ids) {
    out.length += e[x].weight;
    out.bridges.push_back(witness[x]);
  }
  return out;
}
} // namespace eez::daily::board
