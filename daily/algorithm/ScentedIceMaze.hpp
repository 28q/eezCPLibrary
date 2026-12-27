// https://28q.github.io/eezCPLibrary/daily/algorithm/ScentedIceMaze.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScentedIceMaze.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<int> scented_ice_maze(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || a[0][0] != 1 || a.back().back() != 1 ||
      std::int64_t(h) * w > (std::numeric_limits<int>::max() - 1) / 10) {
    throw std::invalid_argument("endpoints/size");
  }
  for (auto const &row : a) {
    for (int x : row) {
      if (x < 0 || x > 4) {
        throw std::invalid_argument("floor");
      }
    }
  }
  int n = h * w, s = 4;
  std::vector<int> dist(n * 10, -1), q{s};
  dist[s] = 0;
  for (std::size_t i = 0; i < q.size(); ++i) {
    int state = q[i], v = state / 10, smell = state % 10 / 5, dir = state % 5;
    if (v == n - 1) {
      return dist[state];
    }
    auto dest = [&](int d) {
      int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
      if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] == 0 || (a[r][c] == 3 && !smell)) {
        return -1;
      }
      return r * w + c;
    };
    bool forced = dir != 4 && dest(dir) >= 0;
    for (int d = 0; d < 4; ++d) {
      if (forced && d != dir) {
        continue;
      }
      int u = dest(d);
      if (u < 0) {
        continue;
      }
      int type = a[u / w][u % w], aroma = type == 4 ? 0 : type == 2 ? 1 : smell;
      int t = 10 * u + 5 * aroma + (type == 4 ? d : 4);
      if (dist[t] < 0) {
        dist[t] = dist[state] + 1;
        q.push_back(t);
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
