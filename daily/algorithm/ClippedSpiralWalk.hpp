// https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedSpiralWalk.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClippedSpiralWalk.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> clipped_spiral_walk(int h, int w, Cell start) {
  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max() - 1 ||
      start.r < 0 || start.r >= h || start.c < 0 || start.c >= w) {
    throw std::invalid_argument("dimensions or start");
  }
  using I = std::int64_t;
  I r = start.r, c = start.c;
  std::vector<Cell> out{start};
  out.reserve(h * w);
  for (I turn = 0; out.size() < static_cast<std::size_t>(h * w); ++turn) {
    int d = static_cast<int>((turn + 1) % 4);
    I len = turn / 2 + 1, lo = 1, hi = len;
    auto clip = [&](I base, int step, int bound) {
      if (step == 0) {
        if (base < 0 || base >= bound) {
          hi = 0;
        }
      } else if (step == 1) {
        lo = std::max(lo, -base);
        hi = std::min(hi, bound - 1 - base);
      } else {
        lo = std::max(lo, base - bound + 1);
        hi = std::min(hi, base);
      }
    };
    clip(r, detail::dr[d], h);
    clip(c, detail::dc[d], w);
    for (I t = lo; t <= hi; ++t) {
      out.push_back(
          {static_cast<int>(r + t * detail::dr[d]), static_cast<int>(c + t * detail::dc[d])});
    }
    r += len * detail::dr[d];
    c += len * detail::dc[d];
  }
  return out;
}
} // namespace eez::daily::board
