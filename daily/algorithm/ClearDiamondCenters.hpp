// https://28q.github.io/eezCPLibrary/daily/algorithm/ClearDiamondCenters.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClearDiamondCenters.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> clear_diamond_centers(const Bits &allowed, int radius) {
  auto [h, w] = detail::bits(allowed);
  if (radius < 0) {
    throw std::invalid_argument("radius");
  }
  std::vector<int> dist(h * w);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int id = r * w + c;
      dist[id] = allowed[r][c] == '1' ? std::min({r + 1, c + 1, h - r, w - c}) : 0;
      if (r) {
        dist[id] = std::min(dist[id], dist[id - w] + 1);
      }
      if (c) {
        dist[id] = std::min(dist[id], dist[id - 1] + 1);
      }
    }
  }
  for (int r = h - 1; r >= 0; --r) {
    for (int c = w - 1; c >= 0; --c) {
      int id = r * w + c;
      if (r + 1 < h) {
        dist[id] = std::min(dist[id], dist[id + w] + 1);
      }
      if (c + 1 < w) {
        dist[id] = std::min(dist[id], dist[id + 1] + 1);
      }
    }
  }
  std::vector<Cell> ans;
  for (int i = 0; i < h * w; ++i) {
    if (dist[i] > radius) {
      ans.push_back({i / w, i % w});
    }
  }
  return ans;
}
} // namespace eez::daily::board
