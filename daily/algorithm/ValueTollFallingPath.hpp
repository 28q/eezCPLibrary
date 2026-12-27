// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueTollFallingPath.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueTollFallingPath.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TollFall {
  std::int64_t cost;
  std::vector<int> columns;
};
inline std::optional<TollFall> value_toll_falling_path(const Matrix &a, const Matrix &toll) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    return {};
  }
  for (auto &row : toll) {
    if (int(row.size()) != w) {
      throw std::invalid_argument("toll width");
    }
    for (int x : row) {
      if (x < 0) {
        throw std::invalid_argument("negative toll");
      }
    }
  }
  for (int r = 0; r < h; ++r) {
    for (int v : a[r]) {
      if (v < 0 || (r + 1 < h && std::size_t(v) >= toll.size())) {
        throw std::invalid_argument("tile value");
      }
    }
  }
  using I = std::int64_t;
  std::vector<I> prev(a[0].begin(), a[0].end()), next(w);
  std::vector<int> parent(h * w);
  for (int r = 1; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      next[c] = INT64_MAX;
      for (int j = 0; j < w; ++j) {
        I v = prev[j] + toll[a[r - 1][j]][c] + a[r][c];
        if (v < next[c]) {
          next[c] = v;
          parent[r * w + c] = j;
        }
      }
    }
    prev.swap(next);
  }
  int c = std::min_element(prev.begin(), prev.end()) - prev.begin();
  TollFall out{prev[c], std::vector<int>(h)};
  for (int r = h - 1; r >= 0; --r) {
    out.columns[r] = c;
    if (r) {
      c = parent[r * w + c];
    }
  }
  return out;
}
} // namespace eez::daily::board
