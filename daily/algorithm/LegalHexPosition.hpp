// https://28q.github.io/eezCPLibrary/daily/algorithm/LegalHexPosition.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LegalHexPosition.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
enum class HexPosition { invalid, ongoing, x_wins, o_wins };
inline HexPosition legal_hex_position(const Bits &g) {
  auto [h, w] = detail::shape(g);
  if (!h || h != w) {
    throw std::invalid_argument("square board");
  }
  int nx = 0, no = 0;
  for (auto &row : g) {
    for (char s : row) {
      if (s == 'X') {
        ++nx;
      } else if (s == 'O') {
        ++no;
      } else if (s != '.') {
        throw std::invalid_argument("stone");
      }
    }
  }
  if (nx != no && nx != no + 1) {
    return HexPosition::invalid;
  }
  auto win = [&](char ch, int ignore) {
    std::vector<char> seen(h * w, 0);
    std::queue<int> q;
    auto visit = [&](int r, int c) {
      if (r < 0 || r >= h || c < 0 || c >= w) {
        return;
      }
      int x = r * w + c;
      if (x == ignore || seen[x] || g[r][c] != ch) {
        return;
      }
      seen[x] = 1;
      q.push(x);
    };
    for (int k = 0; k < h; ++k) {
      visit(ch == 'X' ? 0 : k, ch == 'X' ? k : 0);
    }
    while (!q.empty()) {
      int x = q.front();
      q.pop();
      int r = x / w, c = x % w;
      if (ch == 'X' ? r == h - 1 : c == w - 1) {
        return true;
      }
      for (int d = 0; d < 4; ++d) {
        visit(r + detail::dr[d], c + detail::dc[d]);
      }
      visit(r - 1, c + 1);
      visit(r + 1, c - 1);
    }
    return false;
  };
  bool x = win('X', -1), o = win('O', -1);
  if (!x && !o) {
    return HexPosition::ongoing;
  }
  if ((x && o) || (x && nx != no + 1) || (o && nx != no)) {
    return HexPosition::invalid;
  }
  char c = x ? 'X' : 'O';
  for (int i = 0; i < h * w; ++i) {
    if (g[i / w][i % w] == c && !win(c, i)) {
      return x ? HexPosition::x_wins : HexPosition::o_wins;
    }
  }
  return HexPosition::invalid;
}
} // namespace eez::daily::board
