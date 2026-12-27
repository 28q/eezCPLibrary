// https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorHexFacade.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorHexFacade.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t exterior_hex_facade(const Bits &a) {
  auto [h, w] = detail::bits(a);
  if (!h || !w) {
    return 0;
  }
  if ((std::int64_t(h) + 2) * (std::int64_t(w) + 2) >= std::numeric_limits<int>::max()) {
    throw std::length_error("padded board");
  }
  int H = h + 2, W = w + 2;
  std::vector<unsigned char> seen(H * W);
  std::vector<int> q{0};
  seen[0] = 1;
  std::int64_t ans = 0;
  for (std::size_t i = 0; i < q.size(); ++i) {
    int r = q[i] / W, c = q[i] % W, offset = r % 2 ? 1 : -1;
    for (auto [y, x] :
         {std::pair{r, c - 1}, std::pair{r, c + 1}, std::pair{r - 1, c}, std::pair{r + 1, c},
          std::pair{r - 1, c + offset}, std::pair{r + 1, c + offset}}) {
      if (y < 0 || y >= H || x < 0 || x >= W) {
        continue;
      }
      if (y >= 1 && y <= h && x >= 1 && x <= w && a[y - 1][x - 1] == '1') {
        ++ans;
        continue;
      }
      int j = y * W + x;
      if (!seen[j]) {
        seen[j] = 1;
        q.push_back(j);
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
