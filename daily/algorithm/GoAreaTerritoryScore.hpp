// https://28q.github.io/eezCPLibrary/daily/algorithm/GoAreaTerritoryScore.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoAreaTerritoryScore.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct GoAreaScore {
  int black = 0, white = 0, neutral = 0;
  Bits owners;
};
inline GoAreaScore go_area_territory_score(const Bits &g) {
  auto [h, w] = detail::shape(g);
  GoAreaScore z;
  z.owners = g;
  std::vector<bool> seen(h * w);
  for (int p = 0; p < h * w; ++p) {
    char c = g[p / w][p % w];
    if (c == 'X') {
      ++z.black;
      continue;
    }
    if (c == 'O') {
      ++z.white;
      continue;
    }
    if (c != '.') {
      throw std::invalid_argument("go board");
    }
    if (seen[p]) {
      continue;
    }
    int adj = 0;
    std::vector<int> q{p};
    seen[p] = true;
    for (std::size_t j = 0; j < q.size(); ++j) {
      int u = q[j];
      for (int d = 0; d < 4; ++d) {
        int r = u / w + detail::dr[d], s = u % w + detail::dc[d];
        if (r < 0 || r >= h || s < 0 || s >= w) {
          continue;
        }
        char x = g[r][s];
        if (x == 'X') {
          adj |= 1;
        } else if (x == 'O') {
          adj |= 2;
        } else if (!seen[r * w + s] && x == '.') {
          seen[r * w + s] = true;
          q.push_back(r * w + s);
        }
      }
    }
    char own = adj == 1 ? 'X' : adj == 2 ? 'O' : '.';
    (adj == 1 ? z.black : adj == 2 ? z.white : z.neutral) += int(q.size());
    for (int u : q) {
      z.owners[u / w][u % w] = own;
    }
  }
  return z;
}
} // namespace eez::daily::board
