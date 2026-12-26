// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalPegSolitaire.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalPegSolitaire.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_set>
namespace eez::daily::board {
inline std::pair<int, int> orthogonal_peg_solitaire(const Bits &a) {
  auto [h, w] = detail::shape(a);
  if (h * w > 64) {
    throw std::length_error("peg board");
  }
  using U = std::uint64_t;
  U init = 0;
  std::vector<std::pair<U, U>> tri;
  for (int i = 0; i < h * w; ++i) {
    char x = a[i / w][i % w];
    if (x == '#') {
      continue;
    }
    if (x == 'o') {
      init |= U(1) << i;
    } else if (x != '.') {
      throw std::invalid_argument("peg cell");
    }
    for (int k = 0; k < 4; ++k) {
      int r = i / w + 2 * detail::dr[k], c = i % w + 2 * detail::dc[k];
      if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] == '#') {
        continue;
      }
      int j = r * w + c, m = (i + j) / 2;
      if (a[m / w][m % w] == '#') {
        continue;
      }
      U two = (U(1) << i) | (U(1) << m);
      tri.emplace_back(two, two | (U(1) << j));
    }
  }
  int n = std::popcount(init), best = n;
  if (n > 12) {
    throw std::length_error("peg count");
  }
  std::unordered_set<U> seen;
  auto dfs = [&](auto &&self, U b) -> void {
    if (!seen.insert(b).second) {
      return;
    }
    best = std::min(best, std::popcount(b));
    for (auto [two, all] : tri) {
      if ((b & all) == two) {
        self(self, b ^ all);
      }
    }
  };
  dfs(dfs, init);
  return {best, n - best};
}
} // namespace eez::daily::board
