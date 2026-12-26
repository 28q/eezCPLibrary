// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedLTrominoes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedLTrominoes.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<std::vector<std::array<Cell, 3>>> separated_l_trominoes(Bits g) {
  auto [h, w] = detail::bits(g);
  std::vector<std::array<Cell, 3>> result;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (g[i][j] == '1') {
        std::array<Cell, 3> comp{};
        int count = 1, next = 0, r0 = i, r1 = i, c0 = j, c1 = j;
        comp[0] = {i, j};
        g[i][j] = '0';
        while (next < count) {
          auto [r, c] = comp[next++];
          for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
              int y = r + dy, x = c + dx;
              if (y < 0 || y >= h || x < 0 || x >= w || g[y][x] != '1') {
                continue;
              }
              if (count == 3) {
                return std::nullopt;
              }
              comp[count++] = {y, x};
              g[y][x] = '0';
              r0 = std::min(r0, y);
              r1 = std::max(r1, y);
              c0 = std::min(c0, x);
              c1 = std::max(c1, x);
            }
          }
        }
        if (count != 3 || r1 - r0 != 1 || c1 - c0 != 1) {
          return std::nullopt;
        }
        result.push_back(comp);
      }
    }
  }
  return result;
}
} // namespace eez::daily::board
