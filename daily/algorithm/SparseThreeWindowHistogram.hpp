// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseThreeWindowHistogram.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseThreeWindowHistogram.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <set>
namespace eez::daily::board {
inline std::array<std::int64_t, 10> sparse_three_window_histogram(int h, int w,
                                                                  const std::vector<Cell> &black) {
  if (h < 0 || w < 0) {
    throw std::invalid_argument("size");
  }
  std::set<std::pair<int, int>> seen;
  std::map<std::pair<int, int>, int> counts;
  for (auto p : black) {
    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w || !seen.emplace(p.r, p.c).second) {
      throw std::invalid_argument("black cell");
    }
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3; ++j) {
        int r = p.r - i, c = p.c - j;
        if (r >= 0 && c >= 0 && r <= h - 3 && c <= w - 3) {
          ++counts[{r, c}];
        }
      }
    }
  }
  std::array<std::int64_t, 10> out{};
  out[0] = std::int64_t(std::max(h - 2, 0)) * std::max(w - 2, 0) -
           static_cast<std::int64_t>(counts.size());
  for (auto const &item : counts) {
    ++out[item.second];
  }
  return out;
}
} // namespace eez::daily::board
