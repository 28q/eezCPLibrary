// https://28q.github.io/eezCPLibrary/daily/algorithm/OddEvenSquareFlips.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OddEvenSquareFlips.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int odd_even_square_flips(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int u = std::min(h, w), v = std::max(h, w);
  if (u < 2) {
    return 0;
  }
  if (u >= 4) {
    return -1;
  }
  int q = 1 << u;
  std::vector<int> dp(q), nd(q);
  auto mask = [&](int j) {
    int m = 0;
    for (int i = 0; i < u; ++i) {
      if ((h <= w ? a[i][j] : a[j][i]) == '1') {
        m |= 1 << i;
      }
    }
    return m;
  };
  for (int x = 0; x < q; ++x) {
    dp[x] = std::popcount(unsigned(x ^ mask(0)));
  }
  for (int j = 1; j < v; ++j) {
    int m = mask(j);
    for (int y = 0; y < q; ++y) {
      int best = std::numeric_limits<int>::max();
      for (int x = 0; x < q; ++x) {
        int s = x ^ y;
        if (((s ^ (s >> 1)) & ((q >> 1) - 1)) == (q >> 1) - 1) {
          best = std::min(best, dp[x]);
        }
      }
      nd[y] = best + std::popcount(unsigned(m ^ y));
    }
    dp.swap(nd);
  }
  return *std::min_element(dp.begin(), dp.end());
}
} // namespace eez::daily::board
