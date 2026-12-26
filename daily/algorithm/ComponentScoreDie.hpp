// https://28q.github.io/eezCPLibrary/daily/algorithm/ComponentScoreDie.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComponentScoreDie.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct DieComponentTour {
  std::int64_t score;
  Cell at;
  int direction;
};
inline DieComponentTour component_score_die(const Matrix &a, std::uint64_t steps) {
  auto [h, w] = detail::shape(a);
  if (h < 2 || w < 2) {
    throw std::invalid_argument("board size");
  }
  std::vector<std::int64_t> value(h * w);
  std::vector<bool> seen(h * w);
  for (int s = 0; s < h * w; ++s) {
    if (seen[s]) {
      continue;
    }
    auto x = a[s / w][s % w];
    if (x <= 0) {
      throw std::invalid_argument("score");
    }
    std::vector<int> cells{s};
    seen[s] = true;
    for (std::size_t i = 0; i < cells.size(); ++i) {
      int v = cells[i];
      for (int d = 0; d < 4; ++d) {
        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
        if (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && a[r][c] == x) {
          seen[r * w + c] = true;
          cells.push_back(r * w + c);
        }
      }
    }
    for (int v : cells) {
      value[v] = static_cast<std::int64_t>(cells.size()) * x;
    }
  }
  int top = 1, bottom = 6;
  std::array<int, 4> side{2, 3, 5, 4};
  int r = 0, c = 0, d = 1;
  std::int64_t sum = 0;
  for (std::uint64_t k = 0; k < steps; ++k) {
    int y = r + detail::dr[d], x = c + detail::dc[d];
    if (y < 0 || y >= h || x < 0 || x >= w) {
      d ^= 2;
    }
    r += detail::dr[d];
    c += detail::dc[d];
    int old = top;
    top = side[d ^ 2];
    side[d ^ 2] = bottom;
    bottom = side[d];
    side[d] = old;
    auto gain = value[r * w + c];
    if (sum > std::numeric_limits<std::int64_t>::max() - gain) {
      throw std::overflow_error("score");
    }
    sum += gain;
    d = (d + 4 + (bottom > a[r][c]) - (bottom < a[r][c])) % 4;
  }
  return {sum, {r, c}, d};
}
} // namespace eez::daily::board
