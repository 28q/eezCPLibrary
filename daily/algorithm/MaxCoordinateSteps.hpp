// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxCoordinateSteps.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxCoordinateSteps.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> max_coordinate_steps(Cell s, Cell t) {
  if (s.r < 0 || s.c < 0 || t.r < 0 || t.c < 0) {
    throw std::invalid_argument("nonnegative");
  }
  std::vector<Cell> cur;
  std::optional<std::vector<Cell>> ans;
  auto dfs = [&](auto &&self, Cell p) -> void {
    if (p.r < s.r || p.c < s.c) {
      return;
    }
    cur.push_back(p);
    if (p == s) {
      if (!ans || ans->size() > cur.size()) {
        ans = std::vector<Cell>(cur.rbegin(), cur.rend());
      }
    } else if (p.r == p.c) {
      if (p.r) {
        self(self, {p.r, 0});
        self(self, {0, p.c});
      }
    } else {
      bool row = p.r > p.c;
      int x = std::max(p.r, p.c), y = std::min(p.r, p.c), v = -1;
      if (std::int64_t(x) <= 2LL * y) {
        v = x - y;
      } else if (!(x % 2)) {
        v = x / 2;
      }
      if (v >= 0) {
        self(self, row ? Cell{v, y} : Cell{y, v});
      }
    }
    cur.pop_back();
  };
  dfs(dfs, t);
  return ans;
}
} // namespace eez::daily::board
