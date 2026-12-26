// https://28q.github.io/eezCPLibrary/daily/algorithm/DownDiagonalInkClosures.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownDiagonalInkClosures.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t down_diagonal_ink_closures(const Bits &a, std::uint32_t mod) {
  auto [h, w] = detail::bits(a);
  if (!mod) {
    throw std::invalid_argument("modulus");
  }
  std::vector<std::uint32_t> dp(h + 1);
  dp[h] = 1 % mod;
  for (int c = 0; c < w; ++c) {
    int top = h;
    for (int r = 0; r < h; ++r) {
      if (a[r][c] == '1') {
        top = r;
        break;
      }
    }
    std::vector<std::uint32_t> suf(h + 2), next(h + 1);
    for (int r = h; r >= 0; --r) {
      suf[r] = (std::uint64_t(suf[r + 1]) + dp[r]) % mod;
    }
    for (int r = 0; r <= top; ++r) {
      next[r] = suf[std::max(0, r - 1)];
    }
    dp.swap(next);
  }
  std::uint64_t ans = 0;
  for (auto x : dp) {
    ans = (ans + x) % mod;
  }
  return ans;
}
} // namespace eez::daily::board
