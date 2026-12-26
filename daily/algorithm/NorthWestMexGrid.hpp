// https://28q.github.io/eezCPLibrary/daily/algorithm/NorthWestMexGrid.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NorthWestMexGrid.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint64_t north_west_mex_cell(std::uint64_t r, std::uint64_t c) { return r ^ c; }
inline std::vector<std::vector<std::uint64_t>>
north_west_mex_window(std::uint64_t r, std::uint64_t c, int h, int w) {
  if (h < 0 || w < 0 ||
      (h && std::uint64_t(h - 1) > std::numeric_limits<std::uint64_t>::max() - r) ||
      (w && std::uint64_t(w - 1) > std::numeric_limits<std::uint64_t>::max() - c)) {
    throw std::invalid_argument("window");
  }
  std::vector<std::vector<std::uint64_t>> out(h, std::vector<std::uint64_t>(w));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      out[i][j] = north_west_mex_cell(r + i, c + j);
    }
  }
  return out;
}
} // namespace eez::daily::board
