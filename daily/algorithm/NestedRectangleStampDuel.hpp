// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedRectangleStampDuel.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedRectangleStampDuel.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <deque>
namespace eez::daily::board {
inline std::int64_t nested_rectangle_stamp_duel(const Matrix &a, int A, int B, int C, int D) {
  auto [h, w] = detail::shape(a);
  if (A < 1 || A > h || B < 1 || B > w || C < 1 || C > h || D < 1 || D > w) {
    throw std::invalid_argument("stamp");
  }
  using L = std::int64_t;
  C = std::min(C, A);
  D = std::min(D, B);
  std::vector<std::vector<L>> p(h + 1, std::vector<L>(w + 1));
  for (int r = 0; r < h; ++r) {
    L rowsum = 0;
    for (int c = 0; c < w; ++c) {
      if (a[r][c] < 0) {
        throw std::invalid_argument("negative");
      }
      rowsum += a[r][c];
      p[r + 1][c + 1] = p[r][c + 1] + rowsum;
    }
  }
  auto sum = [&](int r, int c, int x, int y) {
    return (p[r + x][c + y] - p[r][c + y]) - (p[r + x][c] - p[r][c]);
  };
  int rows = h - C + 1, cols = w - B + 1;
  std::vector<std::vector<L>> horizontal(rows, std::vector<L>(cols));
  for (int r = 0; r < rows; ++r) {
    std::deque<std::pair<int, L>> q;
    for (int j = 0; j <= w - D; ++j) {
      L s = sum(r, j, C, D);
      while (!q.empty() && q.back().second <= s) {
        q.pop_back();
      }
      q.emplace_back(j, s);
      int c = j - (B - D);
      while (q.front().first < c) {
        q.pop_front();
      }
      if (c >= 0) {
        horizontal[r][c] = q.front().second;
      }
    }
  }
  L best = 0;
  for (int c = 0; c < cols; ++c) {
    std::deque<int> q;
    for (int i = 0; i < rows; ++i) {
      while (!q.empty() && horizontal[q.back()][c] <= horizontal[i][c]) {
        q.pop_back();
      }
      q.push_back(i);
      int r = i - (A - C);
      while (q.front() < r) {
        q.pop_front();
      }
      if (r >= 0) {
        best = std::max(best, sum(r, c, A, B) - horizontal[q.front()][c]);
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
