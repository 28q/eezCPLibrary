// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedSkewerPacking.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedSkewerPacking.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int ordered_skewer_packing(const Bits &a, std::string order = "RGW") {
  auto [h, w] = detail::shape(a);
  if (order.size() != 3 || order[0] == order[1] || order[0] == order[2] || order[1] == order[2]) {
    throw std::invalid_argument("three distinct colors");
  }
  int ans = 0;
  if (!h || !w) {
    return 0;
  }
  for (std::int64_t d = 0; d < std::int64_t(h) + w - 1; ++d) {
    int blank = 0, hor = -1, ver = -1;
    int low = static_cast<int>(std::max<std::int64_t>(0, d - w + 1)),
        high = static_cast<int>(std::min<std::int64_t>(h - 1, d));
    for (int r = low; r <= high; ++r) {
      int c = int(d - r);
      bool g = a[r][c] == order[1];
      int H = g && c && c + 1 < w && a[r][c - 1] == order[0] && a[r][c + 1] == order[2]
                  ? 1 + std::max(blank, hor)
                  : -1;
      int V = g && r && r + 1 < h && a[r - 1][c] == order[0] && a[r + 1][c] == order[2]
                  ? 1 + std::max(blank, ver)
                  : -1;
      blank = std::max({blank, hor, ver});
      hor = H;
      ver = V;
    }
    ans += std::max({blank, hor, ver});
  }
  return ans;
}
} // namespace eez::daily::board
