// https://28q.github.io/eezCPLibrary/daily/algorithm/ChessCapturePairs.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChessCapturePairs.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::pair<Cell, Cell>> chess_capture_pairs(const Bits &a) {
  if (detail::shape(a) != detail::Shape{8, 8}) {
    throw std::invalid_argument("chess size");
  }
  const std::string legal = ".KQRBNP";
  for (auto &r : a) {
    for (char v : r) {
      if (legal.find(v) == std::string::npos) {
        throw std::invalid_argument("piece");
      }
    }
  }
  std::vector<std::pair<Cell, Cell>> out;
  for (int i = 0; i < 64; ++i) {
    for (int j = 0; j < 64; ++j) {
      if (i != j && a[j / 8][j % 8] != '.') {
        int dy = j / 8 - i / 8, dx = j % 8 - i % 8, y = std::abs(dy), x = std::abs(dx);
        char u = a[i / 8][i % 8];
        bool ok = false;
        switch (u) {
        case 'K':
          ok = std::max(y, x) == 1;
          break;
        case 'N':
          ok = (y * x == 2);
          break;
        case 'P':
          ok = dy == 1 && x == 1;
          break;
        case 'Q':
        case 'R':
        case 'B': {
          bool diag = y == x, line = x == 0 || y == 0;
          ok = (diag && u != 'R') || (line && u != 'B');
          if (ok) {
            int sy = (dy > 0) - (dy < 0), sx = (dx > 0) - (dx < 0);
            for (int k = 1; k < std::max(x, y); ++k) {
              if (a[i / 8 + sy * k][i % 8 + sx * k] != '.') {
                ok = false;
                break;
              }
            }
          }
          break;
        }
        default:
          break;
        }
        if (ok) {
          out.push_back({{i / 8, i % 8}, {j / 8, j % 8}});
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
