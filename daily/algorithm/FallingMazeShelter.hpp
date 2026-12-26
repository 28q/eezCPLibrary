// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingMazeShelter.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingMazeShelter.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline bool falling_maze_shelter(const Bits &a, Cell s, Cell goal) {
  auto [h, w] = detail::bits(a);
  auto ok = [&](Cell u) { return u.r >= 0 && u.r < h && u.c >= 0 && u.c < w; };
  if (!ok(s) || !ok(goal)) {
    throw std::invalid_argument("endpoint");
  }
  if (a[s.r][s.c] == '1') {
    return false;
  }
  std::vector<unsigned char> cur(h * w);
  cur[s.r * w + s.c] = 1;
  for (int t = 0; t < h; ++t) {
    if (cur[goal.r * w + goal.c]) {
      return true;
    }
    std::vector<unsigned char> b(h * w);
    for (int i = 0; i < h * w; ++i) {
      if (cur[i]) {
        for (int y = -1; y <= 1; ++y) {
          for (int x = -1; x <= 1; ++x) {
            Cell p{i / w + y, i % w + x};
            if (!ok(p)) {
              continue;
            }
            int source = p.r - t;
            bool before = source >= 0 && a[source][p.c] == '1',
                 after = source > 0 && a[source - 1][p.c] == '1';
            if (!before && !after) {
              b[p.r * w + p.c] = 1;
            }
          }
        }
      }
    }
    cur.swap(b);
  }
  return std::find(cur.begin(), cur.end(), 1) != cur.end();
}
} // namespace eez::daily::board
