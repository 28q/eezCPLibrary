// https://28q.github.io/eezCPLibrary/daily/algorithm/TurningCostMazeCorridor.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TurningCostMazeCorridor.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
struct TurningMazeCorridor {
  std::int64_t cost;
  Bits cells;
};
inline std::optional<TurningMazeCorridor>
turning_cost_maze_corridor(const std::vector<std::string> &a, Cell s, Cell t, int heading = 1,
                           int turn = 1000, int step = 1) {
  auto [h, w] = detail::shape(a);
  for (auto &r : a) {
    if (r.find_first_not_of(".#") != std::string::npos) {
      throw std::invalid_argument("maze glyph");
    }
  }
  auto ok = [&](int y, int x) { return y >= 0 && x >= 0 && y < h && x < w && a[y][x] == '.'; };
  if (!ok(s.r, s.c) || !ok(t.r, t.c) || heading < 0 || heading > 3 || turn < 1 || step < 1) {
    throw std::invalid_argument("maze parameters");
  }
  if (h * w > INT32_MAX / 4) {
    throw std::length_error("maze states");
  }
  using I = std::int64_t;
  int n = h * w;
  auto search = [&](bool reverse) {
    std::vector<I> d(4 * n, INT64_MAX);
    using P = std::pair<I, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> q;
    auto lower = [&](int i, I v) {
      if (v < d[i]) {
        d[i] = v;
        q.emplace(v, i);
      }
    };
    if (reverse) {
      for (int k = 0; k < 4; ++k) {
        lower((t.r * w + t.c) * 4 + k, 0);
      }
    } else {
      lower((s.r * w + s.c) * 4 + heading, 0);
    }
    while (!q.empty()) {
      auto [cost, i] = q.top();
      q.pop();
      if (cost != d[i]) {
        continue;
      }
      int u = i / 4, k = i % 4;
      lower(u * 4 + (k + 1) % 4, cost + turn);
      lower(u * 4 + (k + 3) % 4, cost + turn);
      int y = u / w + (reverse ? -1 : 1) * detail::dr[k],
          x = u % w + (reverse ? -1 : 1) * detail::dc[k];
      if (ok(y, x)) {
        lower((y * w + x) * 4 + k, cost + step);
      }
    }
    return d;
  };
  auto f = search(false), g = search(true);
  I best = g[(s.r * w + s.c) * 4 + heading];
  if (best == INT64_MAX) {
    return {};
  }
  TurningMazeCorridor z{best, Bits(h, std::string(w, '0'))};
  for (int i = 0; i < 4 * n; ++i) {
    if (f[i] <= best && g[i] == best - f[i]) {
      z.cells[(i / 4) / w][(i / 4) % w] = '1';
    }
  }
  return z;
}
} // namespace eez::daily::board
