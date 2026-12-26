// https://28q.github.io/eezCPLibrary/daily/algorithm/LadderRowConfigurations.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LadderRowConfigurations.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::vector<std::uint32_t> ladder_row_configurations(int h, int w, int start,
                                                            std::uint32_t mod) {
  if (h < 0 || w < 1 || w > 16 || start < 0 || start >= w || !mod) {
    throw std::invalid_argument("ladder dimensions/start/modulus");
  }
  std::vector<std::array<int, 3>> freq(w);
  for (unsigned m = 0; m < (1u << (w - 1)); ++m) {
    if (m & (m << 1)) {
      continue;
    }
    for (int c = 0; c < w; ++c) {
      int to = c;
      if (c && (m >> (c - 1) & 1)) {
        --to;
      } else if (m >> c & 1) {
        ++to;
      }
      ++freq[c][to - c + 1];
    }
  }
  std::vector<std::uint32_t> dp(w), next(w);
  dp[start] = 1 % mod;
  for (int t = 0; t < h; ++t) {
    for (int c = 0; c < w; ++c) {
      std::uint64_t x = 0;
      for (int a = std::max(0, c - 1); a <= std::min(w - 1, c + 1); ++a) {
        x += std::uint64_t(dp[a]) * freq[a][c - a + 1];
      }
      next[c] = static_cast<std::uint32_t>(x % mod);
    }
    dp.swap(next);
  }
  return dp;
}
} // namespace eez::daily::board
