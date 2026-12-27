// https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillSinkLabels.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownhillSinkLabels.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
inline Matrix downhill_sink_labels(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  std::vector<int> ord(n);
  std::iota(ord.begin(), ord.end(), 0);
  std::sort(ord.begin(), ord.end(),
            [&](int i, int j) { return a[i / w][i % w] < a[j / w][j % w]; });
  Matrix ans(h, std::vector<std::int32_t>(w));
  for (int i : ord) {
    int r = i / w, c = i % w, lab = -2;
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y >= 0 && y < h && x >= 0 && x < w && a[y][x] < a[r][c]) {
        int v = ans[y][x];
        lab = lab == -2 ? v : lab == v ? v : -1;
      }
    }
    ans[r][c] = lab == -2 ? i : lab;
  }
  return ans;
}
} // namespace eez::daily::board
