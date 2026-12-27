// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWalkExit.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWalkExit.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Cell alternating_walk_exit(const Bits &a, std::uint64_t k) {
  auto [h, w] = detail::bits(a);
  if (!h || !w || !k) {
    throw std::invalid_argument("positive dimensions and visit");
  }
  std::vector<std::uint64_t> v(h * w);
  v[0] = k - 1;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      auto x = v[r * w + c], e = x / 2 + (a[r][c] == '1' && x % 2);
      if (c + 1 < w) {
        v[r * w + c + 1] += e;
      }
      if (r + 1 < h) {
        v[(r + 1) * w + c] += x - e;
      }
    }
  }
  int r = 0, c = 0;
  while (r < h && c < w) {
    bool east = (a[r][c] == '1') != bool(v[r * w + c] % 2);
    if (east) {
      ++c;
    } else {
      ++r;
    }
  }
  return {r, c};
}
} // namespace eez::daily::board
