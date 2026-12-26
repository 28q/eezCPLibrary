// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerCoasterTour.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerCoasterTour.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CornerCoaster {
  std::string moves;
  std::int64_t score = 0;
  std::optional<Cell> skipped;
};
inline CornerCoaster corner_coaster_tour(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  CornerCoaster x;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] <= 0) {
        throw std::invalid_argument("positive scores required");
      }
      x.score += a[r][c];
      if (!(h & 1) && !(w & 1) && ((r + c) & 1) &&
          (!x.skipped || a[r][c] < a[x.skipped->r][x.skipped->c])) {
        x.skipped = Cell{r, c};
      }
    }
  }
  auto repeat = [&](char ch, int n) { x.moves.append(n, ch); };
  if (h & 1) {
    for (int r = 0; r < h; ++r) {
      repeat((r & 1) ? 'L' : 'R', w - 1);
      if (r + 1 < h) {
        repeat('D', 1);
      }
    }
  } else if (w & 1) {
    for (int c = 0; c < w; ++c) {
      repeat((c & 1) ? 'U' : 'D', h - 1);
      if (c + 1 < w) {
        repeat('R', 1);
      }
    }
  } else {
    int y = x.skipped->r / 2 * 2, col = x.skipped->c / 2 * 2;
    x.score -= a[x.skipped->r][x.skipped->c];
    for (int r = 0; r < y; r += 2) {
      repeat('R', w - 1);
      repeat('D', 1);
      repeat('L', w - 1);
      repeat('D', 1);
    }
    for (int c = 0; c < col; c += 2) {
      x.moves += "DRUR";
    }
    x.moves += (x.skipped->r == y ? "DR" : "RD");
    for (int c = col + 2; c < w; c += 2) {
      x.moves += "RURD";
    }
    for (int r = y + 2; r < h; r += 2) {
      repeat('D', 1);
      repeat('L', w - 1);
      repeat('D', 1);
      repeat('R', w - 1);
    }
  }
  return x;
}
} // namespace eez::daily::board
