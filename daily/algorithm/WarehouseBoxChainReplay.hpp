// https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseBoxChainReplay.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WarehouseBoxChainReplay.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
namespace eez::daily::board {
struct WarehouseReplay {
  std::vector<std::string> board;
  Cell actor;
  std::size_t pushes;
};
inline WarehouseReplay warehouse_box_chain_replay(std::vector<std::string> a,
                                                  const std::string &cmd) {
  auto [h, w] = detail::shape(a);
  Cell p{-1, -1};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '@') {
        if (p.r >= 0) {
          throw std::invalid_argument("multiple actors");
        }
        p = {r, c};
      } else if (a[r][c] != '#' && a[r][c] != '.' && a[r][c] != 'O') {
        throw std::invalid_argument("warehouse tile");
      }
    }
  }
  if (p.r < 0) {
    throw std::invalid_argument("actor missing");
  }
  auto inside = [&](int y, int x) { return y >= 0 && x >= 0 && y < h && x < w; };
  std::size_t pushes = 0;
  for (char ch : cmd) {
    auto d = std::string_view("^>v<").find(ch);
    if (d == std::string_view::npos) {
      throw std::invalid_argument("warehouse command");
    }
    int r = p.r + detail::dr[d], c = p.c + detail::dc[d];
    if (!inside(r, c) || a[r][c] == '#') {
      continue;
    }
    if (a[r][c] == 'O') {
      int y = r, x = c;
      do {
        y += detail::dr[d];
        x += detail::dc[d];
      } while (inside(y, x) && a[y][x] == 'O');
      if (!inside(y, x) || a[y][x] != '.') {
        continue;
      }
      a[y][x] = 'O';
      ++pushes;
    }
    a[p.r][p.c] = '.';
    p = {r, c};
    a[r][c] = '@';
  }
  return {std::move(a), p, pushes};
}
} // namespace eez::daily::board
