// https://28q.github.io/eezCPLibrary/daily/algorithm/NthTogglingGridWalk.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NthTogglingGridWalk.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ToggleWalk {
  Cell exit;
  std::vector<Cell> path;
};
inline ToggleWalk nth_toggling_grid_walk(const Bits &a, std::uint64_t n) {
  auto [h, w] = detail::bits(a);
  if (!h || !w || !n) {
    throw std::invalid_argument("nonempty, n>=1");
  }
  std::vector<std::uint64_t> v(h * w);
  v[0] = n - 1;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      auto z = v[r * w + c], right = z / 2 + ((z & 1) && a[r][c] == '1');
      if (c + 1 < w) {
        v[r * w + c + 1] += right;
      }
      if (r + 1 < h) {
        v[(r + 1) * w + c] += z - right;
      }
    }
  }
  ToggleWalk z{};
  Cell p{0, 0};
  while (p.r < h && p.c < w) {
    z.path.push_back(p);
    if ((a[p.r][p.c] == '1') != bool(v[p.r * w + p.c] & 1)) {
      ++p.c;
    } else {
      ++p.r;
    }
  }
  z.exit = p;
  return z;
}
} // namespace eez::daily::board
