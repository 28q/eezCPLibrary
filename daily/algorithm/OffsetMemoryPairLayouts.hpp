// https://28q.github.io/eezCPLibrary/daily/algorithm/OffsetMemoryPairLayouts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OffsetMemoryPairLayouts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t offset_memory_pair_layouts(int h, int w, const std::vector<Cell> &offsets) {
  if (h < 1 || w < 1 || std::int64_t(h) * w > 20) {
    throw std::invalid_argument("one to twenty cells");
  }
  int n = h * w;
  if (n % 2) {
    return 0;
  }
  std::vector<unsigned> adj(n);
  for (int i = 0; i < n; ++i) {
    for (auto k : offsets) {
      std::int64_t r = std::int64_t(i / w) + k.r, c = std::int64_t(i % w) + k.c;
      if (r >= 0 && r < h && c >= 0 && c < w) {
        int j = int(r) * w + int(c);
        if (i != j) {
          adj[i] |= 1U << j;
          adj[j] |= 1U << i;
        }
      }
    }
  }
  std::vector<std::int64_t> dp(1U << n, -1);
  dp[0] = 1;
  auto cnt = [&](auto &&self, unsigned s) -> std::int64_t {
    if (dp[s] >= 0) {
      return dp[s];
    }
    int i = std::countr_zero(s);
    unsigned rest = s ^ (1U << i), m = rest & adj[i];
    std::int64_t ans = 0;
    while (m) {
      unsigned b = m & (~m + 1);
      ans += self(self, rest ^ b);
      m -= b;
    }
    return dp[s] = ans;
  };
  return cnt(cnt, (1U << n) - 1);
}
} // namespace eez::daily::board
