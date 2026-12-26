// https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorCheeseMelting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorCheeseMelting.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Matrix exterior_cheese_melting(const Bits &g) {
  auto [h, w] = detail::bits(g);
  if (!h || !w ||
      (std::int64_t(h) + 2) * (std::int64_t(w) + 2) > std::numeric_limits<int>::max() - 1) {
    throw std::invalid_argument("dimension");
  }
  int a = h + 2, b = w + 2;
  Bits cheese(a, std::string(b, '0'));
  Matrix time(h, std::vector<std::int32_t>(w));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      cheese[i + 1][j + 1] = g[i][j];
    }
  }
  std::vector<std::uint8_t> external(a * b), touch(a * b);
  std::queue<int> air;
  air.push(0);
  external[0] = 1;
  int t = 0;
  for (;;) {
    std::vector<int> melt;
    while (!air.empty()) {
      int v = air.front();
      air.pop();
      for (int d = 0; d < 4; ++d) {
        int r = v / b + detail::dr[d], c = v % b + detail::dc[d];
        if (r < 0 || r >= a || c < 0 || c >= b) {
          continue;
        }
        int u = r * b + c;
        if (cheese[r][c] == '1') {
          if (++touch[u] == 2) {
            melt.push_back(u);
          }
        } else if (!external[u]) {
          external[u] = 1;
          air.push(u);
        }
      }
    }
    if (melt.empty()) {
      break;
    }
    ++t;
    for (int u : melt) {
      int r = u / b, c = u % b;
      time[r - 1][c - 1] = t;
      cheese[r][c] = '0';
      external[u] = 1;
      air.push(u);
    }
  }
  return time;
}
} // namespace eez::daily::board
