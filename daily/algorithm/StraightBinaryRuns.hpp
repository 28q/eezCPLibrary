// https://28q.github.io/eezCPLibrary/daily/algorithm/StraightBinaryRuns.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StraightBinaryRuns.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
struct BinaryLineRun {
  int length = 0;
  Cell first{-1, -1}, last{-1, -1};
};
inline std::array<BinaryLineRun, 4> straight_binary_runs(const Bits &a) {
  auto [h, w] = detail::bits(a);
  std::array<BinaryLineRun, 4> z{};
  constexpr int dr[] = {0, 1, 1, 1}, dc[] = {1, 0, 1, -1};
  auto on = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '1'; };
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (on(r, c)) {
        for (int d = 0; d < 4; ++d) {
          if (on(r - dr[d], c - dc[d])) {
            continue;
          }
          int u = r, v = c, k = 1;
          while (on(u + dr[d], v + dc[d])) {
            u += dr[d];
            v += dc[d];
            ++k;
          }
          if (k > z[d].length) {
            z[d] = {k, {r, c}, {u, v}};
          }
        }
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
