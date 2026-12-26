// https://28q.github.io/eezCPLibrary/daily/algorithm/ForcedOpeningTimesWalk.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForcedOpeningTimesWalk.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
inline std::optional<std::int64_t> forced_opening_times_walk(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || a[0][0]) {
    throw std::invalid_argument("start time");
  }
  for (auto &row : a) {
    for (auto t : row) {
      if (t < 0) {
        throw std::invalid_argument("negative time");
      }
    }
  }
  if (h * w == 1) {
    return 0;
  }
  if ((h == 1 || a[1][0] > 1) && (w == 1 || a[0][1] > 1)) {
    return std::nullopt;
  }
  using P = std::pair<std::int64_t, int>;
  std::priority_queue<P, std::vector<P>, std::greater<P>> q;
  std::vector<std::int64_t> earliest(h * w, std::numeric_limits<std::int64_t>::max());
  q.push({0, 0});
  earliest[0] = 0;
  while (!q.empty()) {
    auto [t, u] = q.top();
    q.pop();
    if (t != earliest[u]) {
      continue;
    }
    if (u == h * w - 1) {
      return t;
    }
    for (int d = 0; d < 4; ++d) {
      int r = u / w + detail::dr[d], c = u % w + detail::dc[d];
      if (r < 0 || r >= h || c < 0 || c >= w) {
        continue;
      }
      auto arrival = std::max<std::int64_t>(t + 1, a[r][c]);
      arrival += (arrival - t - 1) % 2;
      int v = r * w + c;
      if (arrival < earliest[v]) {
        earliest[v] = arrival;
        q.push({arrival, v});
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
