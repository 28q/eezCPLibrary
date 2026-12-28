// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStripDominoTromino.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStripDominoTromino.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::uint32_t two_strip_domino_tromino(const std::vector<int> &blocked, std::uint32_t mod) {
  if (!mod) {
    throw std::invalid_argument("mod");
  }
  for (int m : blocked) {
    if (m < 0 || m > 3) {
      throw std::invalid_argument("column mask");
    }
  }
  std::array<std::uint32_t, 4> d{1 % mod, 0, 0, 0};
  for (std::size_t c = 0; c < blocked.size(); ++c) {
    std::array<std::uint32_t, 4> e{};
    int next = c + 1 < blocked.size() ? blocked[c + 1] : 3;
    for (int mask = 0; mask < 4; ++mask) {
      if (mask & blocked[c]) {
        continue;
      }
      auto dfs = [&](auto &&self, int used, int out) -> void {
        int cur = used & 3;
        if (cur == 3) {
          e[out] = (std::uint64_t(e[out]) + d[mask]) % mod;
          return;
        }
        int first = (cur & 1) ? 2 : 1;
        for (int piece : {3, 5, 10, 7, 11, 13, 14}) {
          if ((piece & first) && !(piece & used)) {
            self(self, used | piece, out | (piece >> 2));
          }
        }
      };
      dfs(dfs, mask | blocked[c] | (next << 2), 0);
    }
    d = e;
  }
  return d[0];
}
} // namespace eez::daily::board
