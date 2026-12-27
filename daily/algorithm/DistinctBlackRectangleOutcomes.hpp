// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctBlackRectangleOutcomes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctBlackRectangleOutcomes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint64_t distinct_black_rectangle_outcomes(const Bits &a) {
  auto [h0, w0] = detail::bits(a);
  int h = std::min(h0, w0), w = std::max(h0, w0);
  if (!h) {
    return 1;
  }
  auto white = [&](int r, int c) { return (h == h0 ? a[r][c] : a[c][r]) == '0'; };
  std::uint64_t ans = 1;
  std::vector<int> col(w), pre(w + 1);
  for (int top = 0; top < h; ++top) {
    std::fill(col.begin(), col.end(), 0);
    for (int bot = top; bot < h; ++bot) {
      int A = -1, B = -1;
      for (int r = 0; r < w; ++r) {
        bool u = white(top, r), v = white(bot, r);
        col[r] |= v;
        pre[r + 1] = pre[r] + col[r];
        if (u) {
          A = r;
        }
        if (v) {
          B = r;
        }
        if (col[r]) {
          ans += pre[std::min(A, B) + 1];
        }
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
