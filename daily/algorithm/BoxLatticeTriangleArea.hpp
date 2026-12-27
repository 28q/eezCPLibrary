// https://28q.github.io/eezCPLibrary/daily/algorithm/BoxLatticeTriangleArea.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoxLatticeTriangleArea.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<std::array<Cell, 3>> box_lattice_triangle_area(int w, int h, std::int64_t a) {
  if (w < 0 || h < 0 || a <= 0) {
    throw std::invalid_argument("bounds and positive area");
  }
  if (a > std::int64_t(w) * h) {
    return {};
  }
  auto t = (a - 1) / w + 1;
  return std::array<Cell, 3>{Cell{0, 0}, Cell{1, w},
                             Cell{static_cast<int>(t), static_cast<int>(w * t - a)}};
}
} // namespace eez::daily::board
