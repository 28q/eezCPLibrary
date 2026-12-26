// https://28q.github.io/eezCPLibrary/daily/algorithm/CopyingBoardDie.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CopyingBoardDie.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <string_view>
namespace eez::daily::board {
struct CopyingDieState {
  Matrix board;
  Cell position;
  std::array<std::int32_t, 6> faces;
  std::vector<std::int32_t> tops;
};
inline CopyingDieState copying_board_die(Matrix board, Cell p, std::string_view commands,
                                         std::array<std::int32_t, 6> faces = {}) {
  auto [h, w] = detail::shape(board);
  if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
    throw std::invalid_argument("start");
  }
  std::vector<std::int32_t> tops;
  for (char ch : commands) {
    auto d = std::string_view("URDL").find(ch);
    if (d >= 4) {
      throw std::invalid_argument("command");
    }
    int r = p.r + detail::dr[d], c = p.c + detail::dc[d];
    if (r < 0 || r >= h || c < 0 || c >= w) {
      continue;
    }
    p = {r, c};
    auto [a, b, n, s, l, e] = faces;
    if (d == 0) {
      faces = {s, n, a, b, l, e};
    }
    if (d == 1) {
      faces = {l, e, n, s, b, a};
    }
    if (d == 2) {
      faces = {n, s, b, a, l, e};
    }
    if (d == 3) {
      faces = {e, l, n, s, a, b};
    }
    if (board[r][c] == 0) {
      board[r][c] = faces[1];
    } else {
      faces[1] = board[r][c];
      board[r][c] = 0;
    }
    tops.push_back(faces[0]);
  }
  return {std::move(board), p, faces, std::move(tops)};
}
} // namespace eez::daily::board
