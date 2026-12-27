// https://28q.github.io/eezCPLibrary/daily/algorithm/RemovableDividerSquareHole.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemovableDividerSquareHole.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DividerSquare {
  int side;
  Cell corner;
};
inline DividerSquare removable_divider_square_hole(int h, int w, std::vector<int> rows,
                                                   std::vector<int> cols) {
  if (h <= 0 || w <= 0) {
    throw std::invalid_argument("size");
  }
  auto run = [](int n, std::vector<int> &v) {
    std::sort(v.begin(), v.end());
    int last = -1, len = 0, best = 0, first = 0;
    for (auto x : v) {
      if (x <= 0 || x >= n) {
        throw std::invalid_argument("internal line");
      }
      if (x == last) {
        continue;
      }
      len = last == x - 1 ? len + 1 : 1;
      last = x;
      if (len > best) {
        best = len;
        first = x - len;
      }
    }
    return std::pair{best + 1, first};
  };
  auto [a, r] = run(h, rows);
  auto [b, c] = run(w, cols);
  return {std::min(a, b), {r, c}};
}
} // namespace eez::daily::board
