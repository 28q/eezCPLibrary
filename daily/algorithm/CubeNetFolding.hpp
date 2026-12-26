// https://28q.github.io/eezCPLibrary/daily/algorithm/CubeNetFolding.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CubeNetFolding.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline bool cube_net_folding(const Bits &g) {
  auto [h, w] = detail::bits(g);
  Cell seed{-1, -1};
  int tiles = 0;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (g[r][c] == '1') {
        seed = {r, c};
        ++tiles;
      }
    }
  }
  if (tiles != 6) {
    return false;
  }
  using Frame = std::array<int, 3>;
  std::vector<Frame> frame(h * w);
  std::queue<Cell> q;
  frame[seed.r * w + seed.c] = {1, 2, 3};
  q.push(seed);
  bool normals[7]{};
  int seen = 0;
  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();
    auto [x, y, n] = frame[r * w + c];
    if (normals[n + 3]) {
      return false;
    }
    normals[n + 3] = true;
    ++seen;
    std::array<Frame, 4> next = {Frame{x, n, -y}, Frame{-n, y, x}, Frame{x, -n, y},
                                 Frame{n, y, -x}};
    for (int d = 0; d < 4; ++d) {
      int i = r + detail::dr[d], j = c + detail::dc[d];
      if (i < 0 || i >= h || j < 0 || j >= w || g[i][j] != '1') {
        continue;
      }
      Frame &at = frame[i * w + j];
      if (!at[0]) {
        at = next[d];
        q.push({i, j});
      } else if (at != next[d]) {
        return false;
      }
    }
  }
  return seen == 6;
}
} // namespace eez::daily::board
