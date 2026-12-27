// https://28q.github.io/eezCPLibrary/daily/algorithm/RightWallVisitProfile.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightWallVisitProfile.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
enum class WallWalkEnd { returned, isolated, cycle };
struct WallWalkProfile {
  WallWalkEnd end;
  Matrix entries;
};
inline WallWalkProfile right_wall_visit_profile(const Bits &g, Cell s, int dir) {
  auto [h, w] = detail::bits(g);
  if (dir < 0 || dir > 3 || s.r < 0 || s.r >= h || s.c < 0 || s.c >= w || g[s.r][s.c] != '0') {
    throw std::invalid_argument("start");
  }
  std::vector<unsigned char> seen(h * w);
  Matrix cnt(h, std::vector<int>(w));
  Cell p = s;
  for (;;) {
    auto &mask = seen[p.r * w + p.c];
    if (mask & (1 << dir)) {
      return {WallWalkEnd::cycle, std::move(cnt)};
    }
    mask |= 1 << dir;
    bool moved = false;
    for (int off : {1, 0, 3, 2}) {
      int d = (dir + off) % 4;
      Cell q{p.r + detail::dr[d], p.c + detail::dc[d]};
      if (q.r >= 0 && q.r < h && q.c >= 0 && q.c < w && g[q.r][q.c] == '0') {
        p = q;
        dir = d;
        ++cnt[p.r][p.c];
        moved = true;
        break;
      }
    }
    if (!moved) {
      return {WallWalkEnd::isolated, std::move(cnt)};
    }
    if (p == s) {
      return {WallWalkEnd::returned, std::move(cnt)};
    }
  }
}
} // namespace eez::daily::board
