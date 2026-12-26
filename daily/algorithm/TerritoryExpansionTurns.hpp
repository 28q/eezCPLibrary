// https://28q.github.io/eezCPLibrary/daily/algorithm/TerritoryExpansionTurns.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerritoryExpansionTurns.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TerritoryResult {
  Matrix owner;
  std::vector<int> counts;
};
inline TerritoryResult territory_expansion_turns(Matrix a, const std::vector<int> &speed) {
  auto [h, w] = detail::shape(a);
  if (speed.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
    throw std::length_error("factions");
  }
  int p = static_cast<int>(speed.size());
  std::vector<std::queue<int>> front(p);
  std::vector<int> count(p);
  for (int v : speed) {
    if (v <= 0) {
      throw std::invalid_argument("speed");
    }
  }
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int c = a[i][j];
      if (c < -2 || c >= p) {
        throw std::invalid_argument("owner");
      }
      if (c >= 0) {
        front[c].push(i * w + j);
        ++count[c];
      }
    }
  }
  for (;;) {
    bool changed = false;
    for (int side = 0; side < p; ++side) {
      auto &q = front[side];
      for (int layer = 0; layer < speed[side] && !q.empty(); ++layer) {
        auto n = q.size();
        while (n--) {
          int u = q.front();
          q.pop();
          for (int d = 0; d < 4; ++d) {
            int r = u / w + detail::dr[d], c = u % w + detail::dc[d];
            if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] != -1) {
              continue;
            }
            a[r][c] = side;
            ++count[side];
            changed = true;
            q.push(r * w + c);
          }
        }
      }
    }
    if (!changed) {
      break;
    }
  }
  return {std::move(a), std::move(count)};
}
} // namespace eez::daily::board
