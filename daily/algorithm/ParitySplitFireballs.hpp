// https://28q.github.io/eezCPLibrary/daily/algorithm/ParitySplitFireballs.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParitySplitFireballs.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ToroidBall {
  Cell at;
  std::int64_t mass, speed;
  int direction;
  friend bool operator==(const ToroidBall &, const ToroidBall &) = default;
};
inline std::vector<ToroidBall> parity_split_fireballs(int n, std::vector<ToroidBall> balls,
                                                      int rounds) {
  if (n <= 0 || std::int64_t(n) * n > std::numeric_limits<int>::max() - 1 || rounds < 0) {
    throw std::invalid_argument("size");
  }
  constexpr int dr[] = {-1, -1, 0, 1, 1, 1, 0, -1}, dc[] = {0, 1, 1, 1, 0, -1, -1, -1};
  for (auto b : balls) {
    if (b.at.r < 0 || b.at.r >= n || b.at.c < 0 || b.at.c >= n || b.mass <= 0 || b.speed < 0 ||
        b.direction < 0 || b.direction > 7) {
      throw std::invalid_argument("ball");
    }
  }
  for (int k = 0; k < rounds && !balls.empty(); ++k) {
    struct Bucket {
      std::size_t count = 0;
      std::int64_t m = 0, s = 0;
      int mask = 0, d = 0;
    };
    std::vector<Bucket> bank(n * n);
    for (auto b : balls) {
      int d = b.direction, step = static_cast<int>(b.speed % n),
          r = (b.at.r + step * dr[d] + n) % n, c = (b.at.c + step * dc[d] + n) % n;
      auto &t = bank[r * n + c];
      if (t.m > std::numeric_limits<std::int64_t>::max() - b.mass ||
          t.s > std::numeric_limits<std::int64_t>::max() - b.speed) {
        throw std::overflow_error("bucket totals");
      }
      ++t.count;
      t.m += b.mass;
      t.s += b.speed;
      t.mask |= 1 << (d & 1);
      t.d = d;
    }
    balls.clear();
    for (int i = 0; i < n * n; ++i) {
      auto t = bank[i];
      if (t.count == 1) {
        balls.push_back({{i / n, i % n}, t.m, t.s, t.d});
      } else if (t.count > 1 && t.m >= 5) {
        for (int d = t.mask == 3; d < 8; d += 2) {
          balls.push_back({{i / n, i % n}, t.m / 5, t.s / static_cast<std::int64_t>(t.count), d});
        }
      }
    }
  }
  return balls;
}
} // namespace eez::daily::board
