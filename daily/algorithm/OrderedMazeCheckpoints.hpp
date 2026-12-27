// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMazeCheckpoints.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMazeCheckpoints.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CheckpointRoute {
  std::int64_t steps;
  std::vector<Cell> path;
};
inline std::optional<CheckpointRoute> ordered_maze_checkpoints(const Bits &a,
                                                               const std::vector<Cell> &points) {
  auto [h, w] = detail::bits(a);
  for (auto [r, c] : points) {
    if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] != '0') {
      throw std::invalid_argument("checkpoint");
    }
  }
  CheckpointRoute ans{0, {}};
  if (points.empty()) {
    return ans;
  }
  ans.path.push_back(points[0]);
  for (std::size_t k = 1; k < points.size(); ++k) {
    int s = points[k - 1].r * w + points[k - 1].c, t = points[k].r * w + points[k].c;
    if (s == t) {
      continue;
    }
    std::vector<int> prev(h * w, -1), q{s};
    prev[s] = s;
    for (std::size_t z = 0; z < q.size() && prev[t] < 0; ++z) {
      int i = q[z];
      for (int d = 0; d < 4; ++d) {
        int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
        if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '0' && prev[r * w + c] < 0) {
          prev[r * w + c] = i;
          q.push_back(r * w + c);
        }
      }
    }
    if (prev[t] < 0) {
      return std::nullopt;
    }
    std::vector<Cell> seg;
    for (int i = t; i != s; i = prev[i]) {
      seg.push_back({i / w, i % w});
    }
    if (seg.size() >
        static_cast<std::size_t>(std::numeric_limits<std::int64_t>::max() - ans.steps)) {
      throw std::overflow_error("route length");
    }
    ans.steps += static_cast<std::int64_t>(seg.size());
    ans.path.insert(ans.path.end(), seg.rbegin(), seg.rend());
  }
  return ans;
}
} // namespace eez::daily::board
