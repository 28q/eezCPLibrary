// https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestBingoDraw.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestBingoDraw.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct BingoDraw {
  std::size_t turn;
  std::vector<std::pair<char, int>> lines;
};
inline std::optional<BingoDraw> earliest_bingo_draw(int n, const std::vector<Cell> &draws) {
  if (n < 1 || std::int64_t(n) * n > std::numeric_limits<int>::max() - 1) {
    throw std::invalid_argument("board size");
  }
  for (auto p : draws) {
    if (p.r < 0 || p.r >= n || p.c < 0 || p.c >= n) {
      throw std::invalid_argument("draw");
    }
  }
  std::vector<bool> marked(n * n);
  std::vector<int> row(n), col(n);
  int diag = 0, anti = 0;
  for (std::size_t i = 0; i < draws.size(); ++i) {
    auto [r, c] = draws[i];
    if (marked[r * n + c]) {
      continue;
    }
    marked[r * n + c] = true;
    BingoDraw out{i + 1, {}};
    if (++row[r] == n) {
      out.lines.emplace_back('R', r);
    }
    if (++col[c] == n) {
      out.lines.emplace_back('C', c);
    }
    if (r == c && ++diag == n) {
      out.lines.emplace_back('D', 0);
    }
    if (r + c == n - 1 && ++anti == n) {
      out.lines.emplace_back('A', 0);
    }
    if (!out.lines.empty()) {
      return out;
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
