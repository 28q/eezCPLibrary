// https://28q.github.io/eezCPLibrary/daily/algorithm/AllDirectionLabelPaths.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllDirectionLabelPaths.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t all_direction_label_paths(const Bits &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    return 0;
  }
  using L = std::uint64_t;
  constexpr L P = 998244353, F = 665496236;
  std::vector<L> up(w);
  up[0] = 1;
  L placements = 1, answer = 0;
  for (int r = 0; r < h; ++r) {
    L left = 0;
    for (int c = 0; c < w; ++c) {
      char x = a[r][c];
      if (x != 'R' && x != 'D' && x != 'X' && x != '?') {
        throw std::invalid_argument("direction");
      }
      L v = (up[c] + left) % P;
      if (r == h - 1 && c == w - 1) {
        answer = v;
      }
      if (x == '?') {
        placements = placements * 3 % P;
        v = v * F % P;
      }
      left = x == 'D' ? 0 : v;
      up[c] = x == 'R' ? 0 : v;
    }
  }
  return answer * placements % P;
}
} // namespace eez::daily::board
