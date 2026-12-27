// https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardKnightArrangements.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardKnightArrangements.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ForwardKnightRoutes {
  int one_two, two_one, count;
};
inline std::optional<ForwardKnightRoutes> forward_knight_arrangements(int x, int y,
                                                                      int cap = 2000000) {
  if (x < 0 || y < 0 || cap < 0) {
    throw std::invalid_argument("knight bounds");
  }
  std::int64_t a = 2LL * y - x, b = 2LL * x - y;
  if (a < 0 || b < 0 || a % 3 || b % 3) {
    return {};
  }
  a /= 3;
  b /= 3;
  constexpr std::int64_t p = 1000000007;
  auto n = a + b, k = std::min(a, b);
  if (n > cap || n >= p) {
    throw std::length_error("knight steps");
  }
  std::int64_t top = 1, bot = 1;
  for (int i = 1; i <= k; ++i) {
    top = top * (n - k + i) % p;
    bot = bot * i % p;
  }
  std::int64_t inverse = 1;
  for (auto e = p - 2; e; e /= 2) {
    if (e & 1) {
      inverse = inverse * bot % p;
    }
    bot = bot * bot % p;
  }
  return ForwardKnightRoutes{int(a), int(b), int(top * inverse % p)};
}
} // namespace eez::daily::board
