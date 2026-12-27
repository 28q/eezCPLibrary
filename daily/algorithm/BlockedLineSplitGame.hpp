// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedLineSplitGame.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedLineSplitGame.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct LineSplitValue {
  int grundy, winning;
};
inline LineSplitValue blocked_line_split_game(const Bits &a) {
  auto [h, w] = detail::shape(a);
  if (h > 15 || w > 15) {
    throw std::length_error("line-split board");
  }
  if (!h || !w) {
    return {0, 0};
  }
  std::vector<std::vector<int>> R(h, std::vector<int>(w + 1)), C(w, std::vector<int>(h + 1));
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] != '.' && a[r][c] != '#') {
        throw std::invalid_argument("line-split tile");
      }
      int b = a[r][c] == '#';
      R[r][c + 1] = R[r][c] + b;
      C[c][r + 1] = C[c][r] + b;
    }
  }
  std::vector<int> memo(h * w * h * w, -1);
  int winning = 0;
  auto solve = [&](auto &&self, int r, int c, int y, int x) -> int {
    if (r > y || c > x) {
      return 0;
    }
    int &z = memo[((r * w + c) * h + y) * w + x];
    if (z >= 0) {
      return z;
    }
    std::array<bool, 32> seen{};
    int ways = 0;
    auto put = [&](int v, int count) {
      if (v < 32) {
        seen[v] = true;
      }
      if (!v) {
        ways += count;
      }
    };
    for (int i = r; i <= y; ++i) {
      if (R[i][c] == R[i][x + 1]) {
        put(self(self, r, c, i - 1, x) ^ self(self, i + 1, c, y, x), x - c + 1);
      }
    }
    for (int j = c; j <= x; ++j) {
      if (C[j][r] == C[j][y + 1]) {
        put(self(self, r, c, y, j - 1) ^ self(self, r, j + 1, y, x), y - r + 1);
      }
    }
    z = 0;
    while (seen[z]) {
      ++z;
    }
    if (r == 0 && c == 0 && y == h - 1 && x == w - 1) {
      winning = ways;
    }
    return z;
  };
  int g = solve(solve, 0, 0, h - 1, w - 1);
  return {g, winning};
}
} // namespace eez::daily::board
