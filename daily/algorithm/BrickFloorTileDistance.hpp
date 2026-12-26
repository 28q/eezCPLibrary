// https://28q.github.io/eezCPLibrary/daily/algorithm/BrickFloorTileDistance.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickFloorTileDistance.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t brick_floor_tile_distance(std::int64_t x, std::int64_t y, std::int64_t t,
                                              std::int64_t u) {
  constexpr std::int64_t bound = 1000000000000000000LL;
  for (auto a : {x, y, t, u}) {
    if (a < -bound || a > bound) {
      throw std::invalid_argument("coordinate limit");
    }
  }
  if ((x % 2 + 2) % 2 != (y % 2 + 2) % 2) {
    --x;
  }
  if ((t % 2 + 2) % 2 != (u % 2 + 2) % 2) {
    --t;
  }
  std::int64_t dx = std::abs(x - t), dy = std::abs(y - u);
  return dy + std::max<std::int64_t>(0, dx - dy) / 2;
}
} // namespace eez::daily::board
