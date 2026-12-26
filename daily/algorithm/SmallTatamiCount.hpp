// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallTatamiCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallTatamiCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint64_t small_tatami_count(int h, int w, int a, int b) {
  if (h < 0 || w < 0 || std::int64_t(h) * w > 16 || a < 0 || b < 0) {
    throw std::invalid_argument("size/stock");
  }
  int s = h * w;
  if (2LL * a + b != s) {
    return 0;
  }
  unsigned full = (1u << s) - 1;
  auto f = [&](auto &&self, unsigned m, int domino, int mono) -> std::uint64_t {
    if (m == full) {
      return 1;
    }
    int v = std::countr_zero((~m) & full);
    unsigned bit = 1u << v;
    std::uint64_t ans = 0;
    if (mono) {
      ans += self(self, m | bit, domino, mono - 1);
    }
    if (domino) {
      if (v % w + 1 < w && !(m & (bit << 1))) {
        ans += self(self, m | bit | (bit << 1), domino - 1, mono);
      }
      if (v / w + 1 < h && !(m & (bit << w))) {
        ans += self(self, m | bit | (bit << w), domino - 1, mono);
      }
    }
    return ans;
  };
  return f(f, 0, a, b);
}
} // namespace eez::daily::board
