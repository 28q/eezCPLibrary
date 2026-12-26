// https://28q.github.io/eezCPLibrary/daily/algorithm/NoRepeatMonotonePaths.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRepeatMonotonePaths.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int no_repeat_monotone_paths(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h < 1 || w < 1 || h > 10 || w > 10) {
    throw std::invalid_argument("size 1..10");
  }
  std::vector<int> path;
  auto rec = [&](auto &&self, int r, int c) -> int {
    auto v = a[r][c];
    if (std::find(path.begin(), path.end(), v) != path.end()) {
      return 0;
    }
    if (r == h - 1 && c == w - 1) {
      return 1;
    }
    path.push_back(v);
    int ans = 0;
    if (r + 1 < h) {
      ans += self(self, r + 1, c);
    }
    if (c + 1 < w) {
      ans += self(self, r, c + 1);
    }
    path.pop_back();
    return ans;
  };
  return rec(rec, 0, 0);
}
} // namespace eez::daily::board
