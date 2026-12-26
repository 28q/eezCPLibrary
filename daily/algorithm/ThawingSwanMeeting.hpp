// https://28q.github.io/eezCPLibrary/daily/algorithm/ThawingSwanMeeting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThawingSwanMeeting.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int thawing_swan_meeting(Bits g, Cell a, Cell b) {
  auto [h, w] = detail::bits(g);
  auto ok = [&](Cell p) {
    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && g[p.r][p.c] == '0';
  };
  if (!ok(a) || !ok(b)) {
    throw std::invalid_argument("swan position");
  }
  auto near = [&](int v, auto fn) {
    for (int d = 0; d < 4; ++d) {
      int i = v / w + detail::dr[d], j = v % w + detail::dc[d];
      if (i >= 0 && i < h && j >= 0 && j < w) {
        fn(i * w + j);
      }
    }
  };
  std::queue<int> water, reach;
  for (int v = 0; v < h * w; ++v) {
    if (g[v / w][v % w] == '0') {
      water.push(v);
    }
  }
  std::vector<char> seen(h * w);
  reach.push(a.r * w + a.c);
  seen[reach.front()] = 1;
  int target = b.r * w + b.c;
  for (int day = 0;; ++day) {
    std::queue<int> later;
    while (!reach.empty()) {
      int v = reach.front();
      reach.pop();
      if (v == target) {
        return day;
      }
      near(v, [&](int u) {
        if (!seen[u]) {
          seen[u] = 1;
          (g[u / w][u % w] == '0' ? reach : later).push(u);
        }
      });
    }
    auto current = water.size();
    while (current--) {
      int v = water.front();
      water.pop();
      near(v, [&](int u) {
        if (g[u / w][u % w] == '1') {
          g[u / w][u % w] = '0';
          water.push(u);
        }
      });
    }
    reach = std::move(later);
  }
}
} // namespace eez::daily::board
