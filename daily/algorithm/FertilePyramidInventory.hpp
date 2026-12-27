// https://28q.github.io/eezCPLibrary/daily/algorithm/FertilePyramidInventory.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FertilePyramidInventory.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<std::int64_t, std::int64_t> fertile_pyramid_inventory(const Bits &a) {
  auto [h, w] = detail::bits(a);
  auto count = [&](bool flip) {
    std::vector<int> prev(w), next(w);
    std::int64_t ans = 0;
    for (int i = 0; i < h; ++i) {
      int r = flip ? i : h - 1 - i;
      for (int c = 0; c < w; ++c) {
        if (a[r][c] == '0') {
          next[c] = 0;
          continue;
        }
        next[c] = 1 + (c && c + 1 < w ? std::min({prev[c - 1], prev[c], prev[c + 1]}) : 0);
        ans += next[c] - 1;
      }
      prev.swap(next);
    }
    return ans;
  };
  return {count(false), count(true)};
}
} // namespace eez::daily::board
