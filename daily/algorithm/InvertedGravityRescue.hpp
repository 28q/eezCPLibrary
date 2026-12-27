// https://28q.github.io/eezCPLibrary/daily/algorithm/InvertedGravityRescue.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InvertedGravityRescue.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <deque>
namespace eez::daily::board {
inline int inverted_gravity_rescue(const Bits &wall, Cell s, Cell t) {
  auto [h, w] = detail::bits(wall);
  auto floor = [&](int r, int c) {
    return 0 <= r && r < h && 0 <= c && c < w && wall[r][c] == '0';
  };
  if (!floor(s.r, s.c) || !floor(t.r, t.c)) {
    throw std::invalid_argument("endpoint");
  }
  if (std::int64_t(h) * w > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("state count");
  }
  std::vector<int> d(2 * h * w, -1);
  std::deque<std::pair<int, int>> q;
  auto push = [&](int i, int dist, int z) {
    if (d[i] < 0 || dist < d[i]) {
      d[i] = dist;
      if (z) {
        q.emplace_back(i, dist);
      } else {
        q.emplace_front(i, dist);
      }
    }
  };
  push(2 * (s.r * w + s.c), 0, 0);
  while (!q.empty()) {
    auto [i, x] = q.front();
    q.pop_front();
    if (d[i] != x) {
      continue;
    }
    int a = i / 2 / w, b = i / 2 % w, g = i % 2, n = a + (g ? -1 : 1);
    if (a == t.r && b == t.c) {
      return x;
    }
    if (n < 0 || n >= h) {
      continue;
    }
    if (floor(n, b)) {
      push(2 * (n * w + b) + g, x, 0);
      continue;
    }
    for (int c : {b - 1, b + 1}) {
      if (floor(a, c)) {
        push(2 * (a * w + c) + g, x, 0);
      }
    }
    push(i ^ 1, x + 1, 1);
  }
  return -1;
}
} // namespace eez::daily::board
