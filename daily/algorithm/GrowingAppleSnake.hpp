// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingAppleSnake.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingAppleSnake.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t growing_apple_snake(Bits board,
                                        const std::vector<std::pair<std::int64_t, char>> &turns) {
  auto [h, w] = detail::shape(board);
  if (!h || !w || board[0][0] != '.') {
    throw std::invalid_argument("starting cell");
  }
  for (const auto &row : board) {
    for (char ch : row) {
      if (ch != '.' && ch != 'a') {
        throw std::invalid_argument("apple board");
      }
    }
  }
  std::int64_t last = 0;
  for (auto [t, ch] : turns) {
    if (t <= last || (ch != 'L' && ch != 'R')) {
      throw std::invalid_argument("turns");
    }
    last = t;
  }
  std::queue<Cell> body;
  body.push({0, 0});
  board[0][0] = 's';
  int dir = 1;
  std::size_t k = 0;
  for (std::int64_t t = 1;; ++t) {
    Cell p = body.back();
    p.r += detail::dr[dir];
    p.c += detail::dc[dir];
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || board[p.r][p.c] == 's') {
      return t;
    }
    if (board[p.r][p.c] == '.') {
      Cell tail = body.front();
      body.pop();
      board[tail.r][tail.c] = '.';
    }
    body.push(p);
    board[p.r][p.c] = 's';
    if (k < turns.size() && turns[k].first == t) {
      dir = (dir + (turns[k++].second == 'L' ? 3 : 1)) % 4;
    }
    if (t == std::numeric_limits<std::int64_t>::max()) {
      throw std::overflow_error("time");
    }
  }
}
} // namespace eez::daily::board
