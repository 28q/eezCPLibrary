// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingFootCliff.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingFootCliff.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> alternating_foot_cliff(const Bits &b) {
  auto [h, w] = detail::shape(b);
  if (std::int64_t(h) * w > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("states");
  }
  using I = std::int64_t;
  using E = std::pair<I, int>;
  std::vector<I> d(2 * h * w, std::numeric_limits<I>::max());
  std::priority_queue<E, std::vector<E>, std::greater<E>> q;
  for (int p = 0; p < h * w; ++p) {
    char x = b[p / w][p % w];
    if (x == 'S') {
      d[2 * p] = d[2 * p + 1] = 0;
      q.emplace(0, 2 * p);
      q.emplace(0, 2 * p + 1);
    } else if (x != 'T' && x != 'X' && (x < '1' || x > '9')) {
      throw std::invalid_argument("hold");
    }
  }
  while (!q.empty()) {
    auto [v, k] = q.top();
    q.pop();
    if (v != d[k]) {
      continue;
    }
    int p = k / 2;
    if (b[p / w][p % w] == 'T') {
      return v;
    }
    for (int dc = 1; dc <= 3; ++dc) {
      for (int dr = dc - 3; dr <= 3 - dc; ++dr) {
        int r = p / w + dr, c = p % w + (k % 2 ? -dc : dc);
        if (r < 0 || r >= h || c < 0 || c >= w || b[r][c] == 'X') {
          continue;
        }
        char x = b[r][c];
        int t = 2 * (r * w + c) + 1 - k % 2;
        auto nv = v + (x >= '1' && x <= '9' ? x - '0' : 0);
        if (nv < d[t]) {
          d[t] = nv;
          q.emplace(nv, t);
        }
      }
    }
  }
  return {};
}
} // namespace eez::daily::board
