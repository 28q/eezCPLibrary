// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLineDominoTouches.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualLineDominoTouches.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<std::vector<std::pair<Cell, Cell>>> equal_line_domino_touches(int n) {
  if (n < 1) {
    throw std::invalid_argument("size");
  }
  if (n < 3) {
    return std::nullopt;
  }
  using P = std::array<int, 4>;
  const std::array<std::vector<P>, 5> tile{std::vector<P>{{0, 0, 0, 1}, {1, 2, 2, 2}},
                                           std::vector<P>{{0, 0, 0, 1},
                                                          {0, 2, 1, 2},
                                                          {0, 3, 1, 3},
                                                          {1, 0, 1, 1},
                                                          {2, 0, 3, 0},
                                                          {2, 1, 3, 1},
                                                          {2, 2, 2, 3},
                                                          {3, 2, 3, 3}},
                                           std::vector<P>{{0, 0, 1, 0},
                                                          {0, 1, 1, 1},
                                                          {0, 3, 0, 4},
                                                          {1, 4, 2, 4},
                                                          {2, 0, 3, 0},
                                                          {2, 2, 2, 3},
                                                          {3, 1, 3, 2},
                                                          {3, 4, 4, 4},
                                                          {4, 0, 4, 1},
                                                          {4, 2, 4, 3}},
                                           std::vector<P>{{0, 0, 1, 0},
                                                          {0, 2, 0, 3},
                                                          {0, 4, 0, 5},
                                                          {1, 2, 2, 2},
                                                          {1, 4, 1, 5},
                                                          {2, 0, 2, 1},
                                                          {2, 3, 3, 3},
                                                          {3, 0, 3, 1},
                                                          {3, 4, 3, 5},
                                                          {4, 1, 5, 1},
                                                          {4, 2, 5, 2},
                                                          {4, 3, 5, 3}},
                                           std::vector<P>{{0, 2, 0, 3},
                                                          {0, 4, 1, 4},
                                                          {0, 5, 0, 6},
                                                          {1, 0, 1, 1},
                                                          {1, 2, 1, 3},
                                                          {2, 2, 3, 2},
                                                          {2, 4, 3, 4},
                                                          {2, 5, 2, 6},
                                                          {3, 5, 4, 5},
                                                          {4, 0, 4, 1},
                                                          {4, 3, 4, 4},
                                                          {5, 0, 6, 0},
                                                          {5, 1, 6, 1},
                                                          {5, 6, 6, 6}}};
  std::vector<std::pair<Cell, Cell>> out;
  for (int i = 0; i < n;) {
    int size = n - i <= 7 ? n - i : 4;
    for (auto [r, c, y, x] : tile[size - 3]) {
      out.emplace_back(Cell{i + r, i + c}, Cell{i + y, i + x});
    }
    i += size;
  }
  return out;
}
} // namespace eez::daily::board
