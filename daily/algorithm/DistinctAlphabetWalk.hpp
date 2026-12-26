// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAlphabetWalk.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAlphabetWalk.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_set>
namespace eez::daily::board {
inline int distinct_alphabet_walk(const Bits &a, Cell s) {
  auto [h, w] = detail::shape(a);
  if (s.r < 0 || s.r >= h || s.c < 0 || s.c >= w) {
    throw std::invalid_argument("start");
  }
  std::vector<std::uint32_t> bit(h * w);
  for (int i = 0; i < h * w; ++i) {
    char x = a[i / w][i % w];
    if (x < 'A' || x > 'Z') {
      throw std::invalid_argument("uppercase");
    }
    bit[i] = 1u << (x - 'A');
  }
  std::unordered_set<std::uint64_t> seen;
  int best = 0;
  auto dfs = [&](auto &&self, int i, std::uint32_t b) -> void {
    if (!seen.insert((std::uint64_t(i) << 26) | b).second) {
      return;
    }
    best = std::max(best, std::popcount(b));
    for (int k = 0; k < 4; ++k) {
      int r = i / w + detail::dr[k], c = i % w + detail::dc[k];
      if (r >= 0 && r < h && c >= 0 && c < w && !(b & bit[r * w + c])) {
        self(self, r * w + c, b | bit[r * w + c]);
      }
    }
  };
  int i = s.r * w + s.c;
  dfs(dfs, i, bit[i]);
  return best;
}
} // namespace eez::daily::board
