// https://28q.github.io/eezCPLibrary/daily/algorithm/RollingStoneChutes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingStoneChutes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class RollingStoneChutes {
  Bits g;
  int h, w;
  std::vector<std::vector<Cell>> cache;

public:
  explicit RollingStoneChutes(Bits b) : g(std::move(b)) {
    auto s = detail::shape(g);
    h = s.h;
    w = s.w;
    cache.resize(w);
    for (auto &row : g) {
      for (char x : row) {
        if (x != '.' && x != 'X' && x != 'O') {
          throw std::invalid_argument("chute");
        }
      }
    }
  }
  const Bits &board() const { return g; }
  std::optional<Cell> drop(int col) {
    if (col < 0 || col >= w) {
      throw std::out_of_range("column");
    }
    if (!h || g[0][col] != '.') {
      return std::nullopt;
    }
    auto &p = cache[col];
    while (!p.empty() && g[p.back().r][p.back().c] != '.') {
      p.pop_back();
    }
    if (p.empty()) {
      p.push_back({0, col});
    }
    while (true) {
      auto [r, c] = p.back();
      if (r + 1 == h || g[r + 1][c] == 'X') {
        g[r][c] = 'O';
        return p.back();
      }
      if (g[r + 1][c] == '.') {
        p.push_back({r + 1, c});
        continue;
      }
      int next = c;
      for (int dx : {-1, 1}) {
        int x = c + dx;
        if (x >= 0 && x < w && g[r][x] == '.' && g[r + 1][x] == '.') {
          next = x;
          break;
        }
      }
      if (next == c) {
        g[r][c] = 'O';
        return p.back();
      }
      p.push_back({r + 1, next});
    }
  }
};
} // namespace eez::daily::board
