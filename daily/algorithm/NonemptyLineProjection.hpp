// https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyLineProjection.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptyLineProjection.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct LineProjection {
  std::vector<std::string> board;
  std::vector<int> rows, cols;
};
inline LineProjection nonempty_line_projection(const std::vector<std::string> &a,
                                               char empty = '.') {
  auto [h, w] = detail::shape(a);
  std::vector<bool> keep(w);
  LineProjection z;
  for (int r = 0; r < h; ++r) {
    bool any = false;
    for (int c = 0; c < w; ++c) {
      if (a[r][c] != empty) {
        any = true;
        keep[c] = true;
      }
    }
    if (any) {
      z.rows.push_back(r);
    }
  }
  for (int c = 0; c < w; ++c) {
    if (keep[c]) {
      z.cols.push_back(c);
    }
  }
  for (int r : z.rows) {
    std::string v;
    v.reserve(z.cols.size());
    for (auto c : z.cols) {
      v += a[r][c];
    }
    z.board.push_back(std::move(v));
  }
  return z;
}
} // namespace eez::daily::board
