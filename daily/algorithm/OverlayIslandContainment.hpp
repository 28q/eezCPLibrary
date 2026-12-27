// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlayIslandContainment.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlayIslandContainment.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct OverlayIsland {
  Cell seed;
  int cells, overlap;
};
inline std::vector<OverlayIsland> overlay_island_containment(const Bits &base, const Bits &mask) {
  auto [h, w] = detail::bits(base);
  if (detail::bits(mask) != detail::Shape{h, w}) {
    throw std::invalid_argument("shape mismatch");
  }
  std::vector<char> seen(h * w);
  std::vector<OverlayIsland> out;
  std::vector<int> q;
  for (int s = 0; s < h * w; ++s) {
    if (!seen[s] && mask[s / w][s % w] == '1') {
      q.assign(1, s);
      seen[s] = 1;
      int inside = 0;
      for (std::size_t i = 0; i < q.size(); ++i) {
        int t = q[i];
        inside += base[t / w][t % w] == '1';
        for (int d = 0; d < 4; ++d) {
          int r = t / w + detail::dr[d], c = t % w + detail::dc[d];
          if (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && mask[r][c] == '1') {
            seen[r * w + c] = 1;
            q.push_back(r * w + c);
          }
        }
      }
      out.push_back({{s / w, s % w}, int(q.size()), inside});
    }
  }
  return out;
}
} // namespace eez::daily::board
