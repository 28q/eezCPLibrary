// https://28q.github.io/eezCPLibrary/daily/algorithm/PalaceGeneralEscapes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalaceGeneralEscapes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PalacePiece {
  char type;
  Cell at;
};
inline std::vector<Cell> palace_general_escapes(Cell s, const std::vector<PalacePiece> &red) {
  if (s.r < 0 || s.r > 2 || s.c < 3 || s.c > 5) {
    throw std::invalid_argument("palace");
  }
  Bits a(10, std::string(9, '.'));
  Cell king{-1, -1};
  for (auto z : red) {
    auto p = z.at;
    if (p.r < 0 || p.r >= 10 || p.c < 0 || p.c >= 9 || p == s || a[p.r][p.c] != '.' ||
        std::string("GRCH").find(z.type) == std::string::npos) {
      throw std::invalid_argument("red");
    }
    if (z.type == 'G') {
      if (king.r >= 0 || p.r < 7 || p.c < 3 || p.c > 5) {
        throw std::invalid_argument("red general");
      }
      king = p;
    }
    a[p.r][p.c] = z.type;
  }
  if (king.r < 0) {
    throw std::invalid_argument("missing red general");
  }
  auto between = [&](Cell p, Cell q) {
    if (p.r != q.r && p.c != q.c) {
      return -1;
    }
    int dr = (q.r > p.r) - (q.r < p.r), dc = (q.c > p.c) - (q.c < p.c), n = 0;
    for (int r = p.r + dr, c = p.c + dc; r != q.r || c != q.c; r += dr, c += dc) {
      n += a[r][c] != '.';
    }
    return n;
  };
  std::vector<Cell> out;
  if (s.c == king.c && between(s, king) == 0) {
    out.push_back(king);
  }
  for (int d = 0; d < 4; ++d) {
    Cell q{s.r + detail::dr[d], s.c + detail::dc[d]};
    if (q.r < 0 || q.r > 2 || q.c < 3 || q.c > 5) {
      continue;
    }
    char captured = a[q.r][q.c];
    a[q.r][q.c] = '.';
    bool safe = true;
    for (auto z : red) {
      auto p = z.at;
      if (p == q) {
        continue;
      }
      int dr = q.r - p.r, dc = q.c - p.c;
      if (z.type == 'H') {
        if (std::abs(dr) * std::abs(dc) == 2 && a[p.r + dr / 2][p.c + dc / 2] == '.') {
          safe = false;
        }
      } else {
        int n = between(p, q);
        if ((z.type == 'G' && dc == 0 && n == 0) || (z.type == 'R' && n == 0) ||
            (z.type == 'C' && n == 1)) {
          safe = false;
        }
      }
    }
    a[q.r][q.c] = captured;
    if (safe) {
      out.push_back(q);
    }
  }
  return out;
}
} // namespace eez::daily::board
