// https://28q.github.io/eezCPLibrary/daily/algorithm/DualCoastDrainage.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualCoastDrainage.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> dual_coast_drainage(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  std::vector<unsigned char> seen(h * w);
  for (int b = 0; b < 2; ++b) {
    int bit = 1 << b;
    std::vector<int> q;
    auto push = [&](int v) {
      if (!(seen[v] & bit)) {
        seen[v] |= static_cast<unsigned char>(bit);
        q.push_back(v);
      }
    };
    for (int r = 0; r < h && w; ++r) {
      push(r * w + (b ? w - 1 : 0));
    }
    for (int c = 0; c < w && h; ++c) {
      push((b ? h - 1 : 0) * w + c);
    }
    for (std::size_t i = 0; i < q.size(); ++i) {
      int v = q[i];
      for (int d = 0; d < 4; ++d) {
        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
        if (r >= 0 && c >= 0 && r < h && c < w && a[r][c] >= a[v / w][v % w]) {
          push(r * w + c);
        }
      }
    }
  }
  std::vector<Cell> ans;
  for (int v = 0; v < h * w; ++v) {
    if (seen[v] == 3) {
      ans.push_back({v / w, v % w});
    }
  }
  return ans;
}
} // namespace eez::daily::board
