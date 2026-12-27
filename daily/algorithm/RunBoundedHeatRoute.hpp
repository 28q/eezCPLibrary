// https://28q.github.io/eezCPLibrary/daily/algorithm/RunBoundedHeatRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunBoundedHeatRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <tuple>
#include <functional>
namespace eez::daily::board {
inline std::optional<std::int64_t> run_bounded_heat_route(const Matrix &a, Cell s, Cell t, int lo,
                                                          int hi) {
  using I = std::int64_t;
  auto [h, w] = detail::shape(a);
  auto ok = [&](Cell v) { return v.r >= 0 && v.c >= 0 && v.r < h && v.c < w; };
  if (!ok(s) || !ok(t) || lo < 1 || hi < lo) {
    throw std::invalid_argument("heat route");
  }
  for (auto &r : a) {
    for (auto v : r) {
      if (v < 0) {
        throw std::invalid_argument("heat");
      }
    }
  }
  if (s == t) {
    return 0;
  }
  std::vector<std::array<I, 2>> dist(h * w, {INT64_MAX, INT64_MAX});
  using Q = std::tuple<I, int, int>;
  std::priority_queue<Q, std::vector<Q>, std::greater<Q>> pq;
  int start = s.r * w + s.c;
  for (int axis = 0; axis < 2; ++axis) {
    dist[start][axis] = 0;
    pq.emplace(0, start, axis);
  }
  while (!pq.empty()) {
    auto [cost, v, axis] = pq.top();
    pq.pop();
    if (cost != dist[v][axis]) {
      continue;
    }
    if (v == t.r * w + t.c) {
      return cost;
    }
    for (int k = axis; k < 4; k += 2) {
      int y = v / w, x = v % w;
      I sum = cost;
      for (int j = 1; j <= std::min(hi, std::max(h, w)); ++j) {
        y += detail::dr[k];
        x += detail::dc[k];
        if (y < 0 || x < 0 || y >= h || x >= w) {
          break;
        }
        if (sum > INT64_MAX - a[y][x]) {
          break;
        }
        sum += a[y][x];
        int u = y * w + x;
        if (j >= lo && sum < dist[u][axis ^ 1]) {
          dist[u][axis ^ 1] = sum;
          pq.emplace(sum, u, axis ^ 1);
        }
      }
    }
  }
  return {};
}
} // namespace eez::daily::board
