// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedIntersectionCorners.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedIntersectionCorners.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CornerSignal {
  int north_south, east_west, phase;
};
inline std::int64_t timed_intersection_corners(const std::vector<std::vector<CornerSignal>> &g) {
  auto [h, w] = detail::shape(g);
  if (!h || !w || h * w > 1000000) {
    throw std::invalid_argument("city size");
  }
  for (auto &row : g) {
    for (auto s : row) {
      if (s.north_south <= 0 || s.east_west <= 0) {
        throw std::invalid_argument("signal cycle");
      }
    }
  }
  using I = std::int64_t;
  using P = std::pair<I, int>;
  int H = 2 * h, W = 2 * w, src = (H - 1) * W, goal = W - 1;
  std::vector<I> dist(H * W, INT64_MAX);
  std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
  dist[src] = 0;
  pq.emplace(0, src);
  while (!pq.empty()) {
    auto [t, i] = pq.top();
    pq.pop();
    if (t != dist[i]) {
      continue;
    }
    if (i == goal) {
      return t;
    }
    int r = i / W, c = i % W;
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y < 0 || y >= H || x < 0 || x >= W) {
        continue;
      }
      I v = t + 2;
      if (y / 2 == r / 2 && x / 2 == c / 2) {
        auto s = g[r / 2][c / 2];
        I cycle = I(s.north_south) + s.east_west, phase = (t - s.phase) % cycle;
        if (phase < 0) {
          phase += cycle;
        }
        I wait = (y != r ? (phase < s.north_south ? 0 : cycle - phase)
                         : (phase < s.north_south ? s.north_south - phase : 0));
        v = t + wait + 1;
      }
      int j = y * W + x;
      if (v < dist[j]) {
        dist[j] = v;
        pq.emplace(v, j);
      }
    }
  }
  throw std::logic_error("connected corners");
}
} // namespace eez::daily::board
