// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCellEmblemRepair.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleCellEmblemRepair.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct EmblemRepair {
  int before = 0, best = 0;
  std::optional<std::pair<Cell, char>> edit;
};
inline EmblemRepair single_cell_emblem_repair(const Bits &b, const Bits &motif) {
  auto [h, w] = detail::shape(b);
  if (detail::shape(motif) != detail::Shape{2, 2}) {
    throw std::invalid_argument("2x2 motif");
  }
  int n = h * w;
  std::array<char, 4> p{motif[0][0], motif[0][1], motif[1][0], motif[1][1]};
  std::vector<std::array<int, 4>> gain(n);
  std::vector<int> loss(n);
  EmblemRepair ans;
  for (int r = 0; r + 1 < h; ++r) {
    for (int c = 0; c + 1 < w; ++c) {
      int diff = 0, which = 0;
      for (int j = 0; j < 4; ++j) {
        if (b[r + j / 2][c + j % 2] != p[j]) {
          ++diff;
          which = j;
        }
      }
      if (!diff) {
        ++ans.before;
        for (int j = 0; j < 4; ++j) {
          ++loss[(r + j / 2) * w + c + j % 2];
        }
      }
      if (diff == 1) {
        int id = (r + which / 2) * w + c + which % 2;
        for (int j = 0; j < 4; ++j) {
          if (p[j] == p[which]) {
            ++gain[id][j];
          }
        }
      }
    }
  }
  ans.best = ans.before;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < 4; ++j) {
      int v = ans.before - loss[i] + gain[i][j];
      if (p[j] != b[i / w][i % w] && v > ans.best) {
        ans.best = v;
        ans.edit = std::pair{Cell{i / w, i % w}, p[j]};
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
