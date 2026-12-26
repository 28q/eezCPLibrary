// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedBulbGarden.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedBulbGarden.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Bits timed_bulb_garden(const Bits &initial, std::uint64_t t) {
  auto [h, w] = detail::bits(initial);
  if (t < 1) {
    throw std::invalid_argument("positive time");
  }
  if (t == 1) {
    return initial;
  }
  if (!(t & 1)) {
    return Bits(h, std::string(w, '1'));
  }
  auto next = [&](const Bits &a) {
    Bits b(h, std::string(w, '1'));
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        if (a[r][c] == '1') {
          b[r][c] = '0';
          for (int j = 0; j < 4; ++j) {
            int y = r + detail::dr[j], x = c + detail::dc[j];
            if (y >= 0 && y < h && x >= 0 && x < w) {
              b[y][x] = '0';
            }
          }
        }
      }
    }
    return b;
  };
  auto a = next(initial);
  return t % 4 == 3 ? a : next(a);
}
} // namespace eez::daily::board
