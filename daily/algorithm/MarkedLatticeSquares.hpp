// https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedLatticeSquares.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedLatticeSquares.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t marked_lattice_squares(const Bits &g) {
  auto [h, w] = detail::bits(g);
  std::vector<std::pair<int, int>> pts;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (g[i][j] == '1') {
        pts.push_back({i, j});
      }
    }
  }
  std::int64_t ans = 0;
  auto has = [&](std::int64_t r, std::int64_t c) {
    return r >= 0 && r < h && c >= 0 && c < w && g[r][c] == '1';
  };
  for (auto a : pts) {
    for (auto b : pts) {
      if (a >= b) {
        continue;
      }
      std::int64_t dy = b.first - a.first, dx = b.second - a.second;
      auto cr = a.first + dx, cc = a.second - dy, dr = b.first + dx, dc = b.second - dy;
      if (has(cr, cc) && has(dr, dc) && a < std::pair{int(cr), int(cc)} &&
          a < std::pair{int(dr), int(dc)}) {
        ++ans;
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
