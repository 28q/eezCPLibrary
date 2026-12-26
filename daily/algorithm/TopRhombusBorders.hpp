// https://28q.github.io/eezCPLibrary/daily/algorithm/TopRhombusBorders.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopRhombusBorders.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
inline std::vector<std::int64_t> top_rhombus_borders(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  using V = std::vector<std::vector<std::int64_t>>;
  V plus(h + 1, std::vector<std::int64_t>(w + 1)), minus = plus;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      plus[r + 1][c + 1] = plus[r][c] + a[r][c];
      minus[r + 1][c] = minus[r][c + 1] + a[r][c];
    }
  }
  std::set<std::int64_t> top;
  auto offer = [&](std::int64_t x) {
    top.insert(x);
    if (top.size() > 3) {
      top.erase(top.begin());
    }
  };
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      offer(a[r][c]);
      int maxd = std::min({(h - 1 - r) / 2, c, w - 1 - c});
      for (int d = 1; d <= maxd; ++d) {
        int m = r + d, b = m + d, l = c - d, t = c + d;
        auto p = plus[m + 1][t + 1] - plus[r][c];
        auto q = minus[m + 1][l] - minus[r][c + 1];
        auto s = plus[b + 1][c + 1] - plus[m][l];
        auto z = minus[b + 1][c] - minus[m][t + 1];
        offer(p + q + s + z - a[r][c] - a[m][l] - a[m][t] - a[b][c]);
      }
    }
  }
  return {top.rbegin(), top.rend()};
}
} // namespace eez::daily::board
