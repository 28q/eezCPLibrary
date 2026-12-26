// https://28q.github.io/eezCPLibrary/daily/algorithm/SaddleFreeGridPermutations.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SaddleFreeGridPermutations.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int saddle_free_grid_permutations(int h, int w) {
  if (h < 1 || w < 1 || std::int64_t(h) * w > 1000000) {
    throw std::invalid_argument("dimensions");
  }
  int n = h * w;
  constexpr std::int64_t P = 998244353;
  std::vector<std::int64_t> f(n + 1, 1);
  for (int i = 1; i <= n; ++i) {
    f[i] = f[i - 1] * i % P;
  }
  auto x = f[h + w - 1];
  std::int64_t inv = 1;
  for (int e = P - 2; e; e /= 2) {
    if (e % 2) {
      inv = inv * x % P;
    }
    x = x * x % P;
  }
  auto bad = f[n] * n % P * f[h - 1] % P * f[w - 1] % P * inv % P;
  return (f[n] + P - bad) % P;
}
} // namespace eez::daily::board
