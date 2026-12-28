// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicGardenColoring.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicGardenColoring.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Bits>
lexicographic_garden_coloring(Bits a, std::string palette = "ABCDEFGHIJKLMNOPQRSTUVWXYZ") {
  auto [h, w] = detail::shape(a);
  if (palette.size() < 5 || !std::is_sorted(palette.begin(), palette.end()) ||
      std::adjacent_find(palette.begin(), palette.end()) != palette.end() ||
      palette.front() < 'A' || palette.back() > 'Z') {
    throw std::invalid_argument("five or more distinct sorted capitals");
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char x = a[r][c];
      if (x == '.') {
        continue;
      }
      if (palette.find(x) == std::string::npos) {
        throw std::invalid_argument("color");
      }
      if ((r && a[r - 1][c] == x) || (c && a[r][c - 1] == x)) {
        return {};
      }
    }
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '.') {
        for (char x : palette) {
          bool ok = true;
          for (int d = 0; d < 4; ++d) {
            int u = r + detail::dr[d], v = c + detail::dc[d];
            if (u >= 0 && u < h && v >= 0 && v < w && a[u][v] == x) {
              ok = false;
            }
          }
          if (ok) {
            a[r][c] = x;
            break;
          }
        }
      }
    }
  }
  return a;
}
} // namespace eez::daily::board
