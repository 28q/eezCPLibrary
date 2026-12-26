// https://28q.github.io/eezCPLibrary/daily/algorithm/RechargeLitterTour.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RechargeLitterTour.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<int> recharge_litter_tour(const Bits &g, int capacity) {
  auto [h, w] = detail::shape(g);
  if (!h || !w || h > 20 || w > 20 || capacity < 0 || capacity > 50) {
    throw std::invalid_argument("size/capacity");
  }
  int n = h * w, s = -1, m = 0;
  std::vector<int> items(n);
  for (int i = 0; i < n; ++i) {
    char x = g[i / w][i % w];
    if (x == 'S') {
      if (s >= 0) {
        throw std::invalid_argument("multiple starts");
      }
      s = i;
    } else if (x == 'L') {
      if (m == 10) {
        throw std::invalid_argument("too much litter");
      }
      items[i] = 1 << m++;
    } else if (x != 'R' && x != 'X' && x != '.') {
      throw std::invalid_argument("cell");
    }
  }
  if (s < 0) {
    throw std::invalid_argument("no start");
  }
  int full = (1 << m) - 1;
  std::vector<signed char> best((1 << m) * n, -1);
  struct State {
    int v, mask, e;
  };
  std::vector<State> q{{s, 0, capacity}}, next;
  best[s] = static_cast<signed char>(capacity);
  for (int d = 0; !q.empty(); ++d) {
    next.clear();
    for (auto p : q) {
      if (p.mask == full) {
        return d;
      }
      if (!p.e) {
        continue;
      }
      for (int i = 0; i < 4; ++i) {
        int r = p.v / w + detail::dr[i], c = p.v % w + detail::dc[i];
        if (r < 0 || r >= h || c < 0 || c >= w || g[r][c] == 'X') {
          continue;
        }
        int v = r * w + c, mask = p.mask | items[v], e = g[r][c] == 'R' ? capacity : p.e - 1;
        auto &record = best[mask * n + v];
        if (e > record) {
          record = static_cast<signed char>(e);
          next.push_back({v, mask, e});
        }
      }
    }
    q.swap(next);
  }
  return std::nullopt;
}
} // namespace eez::daily::board
