// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoByTwoPatternTiling.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoByTwoPatternTiling.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> two_by_two_pattern_tiling(Bits a) {
  auto [h, w] = detail::bits(a);
  std::vector<Cell> p;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '1') {
        if (r + 1 == h || c + 1 == w || a[r + 1][c] != '1' || a[r][c + 1] != '1' ||
            a[r + 1][c + 1] != '1') {
          return {};
        }
        p.push_back({r, c});
        a[r][c] = a[r + 1][c] = a[r][c + 1] = a[r + 1][c + 1] = '0';
      }
    }
  }
  return p;
}
} // namespace eez::daily::board
