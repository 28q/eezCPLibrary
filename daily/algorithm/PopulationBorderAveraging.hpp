// https://28q.github.io/eezCPLibrary/daily/algorithm/PopulationBorderAveraging.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PopulationBorderAveraging.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PopulationResult {
  std::int64_t days;
  Matrix board;
};
inline PopulationResult population_border_averaging(Matrix a, int low, int high) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || low <= 0 || low > high) {
    throw std::invalid_argument("limits");
  }
  for (auto &row : a) {
    for (int x : row) {
      if (x < 0) {
        throw std::invalid_argument("population");
      }
    }
  }
  int n = h * w;
  std::int64_t days = 0;
  for (;;) {
    Matrix next = a;
    std::vector<char> used(n);
    bool changed = false;
    for (int start = 0; start < n; ++start) {
      if (!used[start]) {
        std::vector<int> component{start};
        used[start] = 1;
        std::int64_t sum = 0;
        for (std::size_t k = 0; k < component.size(); ++k) {
          int v = component[k], i = v / w, j = v % w;
          sum += a[i][j];
          for (int d = 0; d < 4; ++d) {
            int r = i + detail::dr[d], c = j + detail::dc[d];
            if (r < 0 || r >= h || c < 0 || c >= w || used[r * w + c]) {
              continue;
            }
            auto diff = std::abs(std::int64_t(a[i][j]) - a[r][c]);
            if (diff >= low && diff <= high) {
              used[r * w + c] = 1;
              component.push_back(r * w + c);
            }
          }
        }
        if (component.size() > 1) {
          changed = true;
          int value = static_cast<int>(sum / static_cast<std::int64_t>(component.size()));
          for (int v : component) {
            next[v / w][v % w] = value;
          }
        }
      }
    }
    if (!changed) {
      return {days, std::move(a)};
    }
    if (days == std::numeric_limits<std::int64_t>::max()) {
      throw std::overflow_error("days");
    }
    ++days;
    a = std::move(next);
  }
}
} // namespace eez::daily::board
