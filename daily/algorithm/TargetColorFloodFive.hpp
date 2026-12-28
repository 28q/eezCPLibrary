// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetColorFloodFive.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetColorFloodFive.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
struct FiveFloodResult {
  int cells;
  std::array<int, 5> colors;
};
inline FiveFloodResult target_color_flood_five(const Matrix &a, int target) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || h > 8 || w > 8 || target < 1 || target > 6) {
    throw std::invalid_argument("board");
  }
  using U = std::uint64_t;
  std::array<U, 7> colors{};
  std::array<U, 64> adj{};
  for (int p = 0; p < h * w; ++p) {
    int x = a[p / w][p % w];
    if (x < 1 || x > 6) {
      throw std::invalid_argument("color");
    }
    colors[x] |= U(1) << p;
    for (int d = 0; d < 4; ++d) {
      int r = p / w + detail::dr[d], c = p % w + detail::dc[d];
      if (r >= 0 && r < h && c >= 0 && c < w) {
        adj[p] |= U(1) << (r * w + c);
      }
    }
  }
  auto grow = [&](U s, int c) {
    U todo = s;
    while (todo) {
      int p = std::countr_zero(todo);
      todo &= todo - 1;
      U fresh = adj[p] & colors[c] & ~s;
      s |= fresh;
      todo |= fresh;
    }
    return s;
  };
  FiveFloodResult z{-1, {}};
  std::array<int, 5> seq{};
  auto dfs = [&](auto &&self, int i, U s) -> void {
    if (i == 4) {
      seq[i] = target;
      int k = std::popcount(grow(s, target));
      if (k > z.cells) {
        z = {k, seq};
      }
      return;
    }
    for (int c = 1; c <= 6; ++c) {
      seq[i] = c;
      self(self, i + 1, grow(s, c));
    }
  };
  dfs(dfs, 0, grow(1, a[0][0]));
  return z;
}
} // namespace eez::daily::board
