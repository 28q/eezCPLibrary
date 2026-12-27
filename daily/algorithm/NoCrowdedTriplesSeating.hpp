// https://28q.github.io/eezCPLibrary/daily/algorithm/NoCrowdedTriplesSeating.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoCrowdedTriplesSeating.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::int64_t no_crowded_seating_capacity(int h, int w) {
  if (h < 0 || w < 0) {
    throw std::invalid_argument("negative dimension");
  }
  auto n = std::int64_t(h) * w;
  if (std::min(h, w) < 3) {
    int l = std::max(h, w);
    return std::int64_t(std::min(h, w)) * (l - l / 3);
  }
  return n - n / 3;
}
inline Bits no_crowded_seating_layout(int h, int w) {
  if (h < 0 || w < 0 || std::int64_t(h) * w > 10000000) {
    throw std::invalid_argument("layout bounds");
  }
  Bits b(h, std::string(w, '0'));
  int least = 0;
  if (std::min(h, w) >= 3) {
    std::array<int, 3> cnt{};
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        ++cnt[(r + c) % 3];
      }
    }
    least = std::min_element(cnt.begin(), cnt.end()) - cnt.begin();
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      b[r][c] = std::min(h, w) < 3 ? char('0' + ((h <= w ? c : r) % 3 != 2))
                                   : char('0' + ((r + c) % 3 != least));
    }
  }
  return b;
}
} // namespace eez::daily::board
