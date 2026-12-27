// https://28q.github.io/eezCPLibrary/daily/algorithm/SwappedTransposeMatrixView.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwappedTransposeMatrixView.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
class SwappedTransposeMatrixView {
  std::vector<int> f[2], back[2];
  bool tr = false;
  void exch(int a, int i, int j) {
    int x = f[a].at(i), y = f[a].at(j);
    std::swap(f[a][i], f[a][j]);
    std::swap(back[a][x], back[a][y]);
  }

public:
  SwappedTransposeMatrixView(int h, int w) {
    if (h < 0 || w < 0) {
      throw std::invalid_argument("shape");
    }
    for (int a = 0; a < 2; ++a) {
      f[a].resize(a ? w : h);
      std::iota(f[a].begin(), f[a].end(), 0);
      back[a] = f[a];
    }
  }
  int height() const { return static_cast<int>(f[tr].size()); }
  int width() const { return static_cast<int>(f[!tr].size()); }
  void transpose() { tr = !tr; }
  void swap_rows(int i, int j) { exch(tr, i, j); }
  void swap_cols(int i, int j) { exch(!tr, i, j); }
  Cell original(Cell p) const {
    if (tr) {
      std::swap(p.r, p.c);
    }
    return {f[0].at(p.r), f[1].at(p.c)};
  }
  Cell current(Cell p) const {
    Cell q{back[0].at(p.r), back[1].at(p.c)};
    if (tr) {
      std::swap(q.r, q.c);
    }
    return q;
  }
};
} // namespace eez::daily::board
