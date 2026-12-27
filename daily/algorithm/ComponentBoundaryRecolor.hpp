// https://28q.github.io/eezCPLibrary/daily/algorithm/ComponentBoundaryRecolor.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComponentBoundaryRecolor.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct RecoloredBorder {
  Matrix colors;
  std::vector<Cell> cells;
};
inline RecoloredBorder component_boundary_recolor(const Matrix &a, Cell s, int color) {
  auto [h, w] = detail::shape(a);
  if (s.r < 0 || s.c < 0 || s.r >= h || s.c >= w) {
    throw std::invalid_argument("start");
  }
  int target = a[s.r][s.c];
  RecoloredBorder out{a, {}};
  std::vector<Cell> q{s};
  std::vector<bool> seen(h * w);
  seen[s.r * w + s.c] = true;
  for (std::size_t t = 0; t < q.size(); ++t) {
    auto p = q[t];
    bool border = false;
    for (int d = 0; d < 4; ++d) {
      int r = p.r + detail::dr[d], c = p.c + detail::dc[d];
      if (r < 0 || c < 0 || r >= h || c >= w || a[r][c] != target) {
        border = true;
        continue;
      }
      if (!seen[r * w + c]) {
        seen[r * w + c] = true;
        q.push_back({r, c});
      }
    }
    if (border) {
      out.cells.push_back(p);
      out.colors[p.r][p.c] = color;
    }
  }
  return out;
}
} // namespace eez::daily::board
