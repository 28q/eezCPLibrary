// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicGrassTollRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicGrassTollRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
inline std::int64_t periodic_grass_toll_route(const Matrix &fee, Cell s, Cell t, int step,
                                              int period) {
  auto [h, w] = detail::shape(fee);
  auto ok = [&](Cell a) { return a.r >= 0 && a.r < h && a.c >= 0 && a.c < w; };
  if (period <= 0 || step < 0 || !ok(s) || !ok(t)) {
    throw std::invalid_argument("route");
  }
  if (std::int64_t(h) * w * period >= std::numeric_limits<int>::max()) {
    throw std::length_error("states");
  }
  for (auto &row : fee) {
    for (int v : row) {
      if (v < 0) {
        throw std::invalid_argument("negative toll");
      }
    }
  }
  using L = std::int64_t;
  using P = std::pair<L, int>;
  std::vector<L> d(h * w * period, -1);
  std::priority_queue<P, std::vector<P>, std::greater<P>> q;
  int src = (s.r * w + s.c) * period;
  d[src] = 0;
  q.emplace(0, src);
  while (!q.empty()) {
    auto [x, i] = q.top();
    q.pop();
    if (d[i] != x) {
      continue;
    }
    int p = i / period, g = (i % period + 1) % period;
    if (p == t.r * w + t.c) {
      return x;
    }
    for (int k = 0; k < 4; ++k) {
      Cell b{p / w + detail::dr[k], p % w + detail::dc[k]};
      if (!ok(b)) {
        continue;
      }
      int j = (b.r * w + b.c) * period + g;
      L y = x + step + (g ? 0 : fee[b.r][b.c]);
      if (d[j] < 0 || y < d[j]) {
        d[j] = y;
        q.emplace(y, j);
      }
    }
  }
  throw std::logic_error("connected board");
}
} // namespace eez::daily::board
