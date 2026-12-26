// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseTrapMonotonePaths.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseTrapMonotonePaths.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int sparse_trap_monotone_paths(int h, int w, const std::vector<Cell> &traps) {
  constexpr int mod = 1000000007;
  if (h < 1 || w < 1 || std::int64_t(h) + w - 2 >= mod) {
    throw std::invalid_argument("dimensions");
  }
  std::vector<std::pair<int, int>> points;
  bool blocked = false;
  for (auto p : traps) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::invalid_argument("trap");
    }
    blocked |= (p.r == 0 && p.c == 0) || (p.r == h - 1 && p.c == w - 1);
    points.emplace_back(p.r, p.c);
  }
  if (blocked) {
    return 0;
  }
  std::sort(points.begin(), points.end());
  points.erase(std::unique(points.begin(), points.end()), points.end());
  points.emplace_back(h - 1, w - 1);
  int L = h + w - 2;
  std::vector<int> f(L + 1, 1), inv(L + 1, 1);
  for (int i = 1; i <= L; ++i) {
    f[i] = std::int64_t(f[i - 1]) * i % mod;
  }
  auto power = [&](std::int64_t a, int t) {
    std::int64_t x = 1;
    while (t) {
      if (t & 1) {
        x = x * a % mod;
      }
      a = a * a % mod;
      t >>= 1;
    }
    return static_cast<int>(x);
  };
  inv[L] = power(f[L], mod - 2);
  for (int i = L; i > 0; --i) {
    inv[i - 1] = std::int64_t(inv[i]) * i % mod;
  }
  auto ways = [&](int r, int c) -> std::int64_t {
    if (r < 0 || c < 0) {
      return 0;
    }
    return std::int64_t(f[r + c]) * inv[r] % mod * inv[c] % mod;
  };
  std::vector<int> dp(points.size());
  for (std::size_t i = 0; i < points.size(); ++i) {
    auto [r, c] = points[i];
    std::int64_t x = ways(r, c);
    for (std::size_t j = 0; j < i; ++j) {
      auto [a, b] = points[j];
      x = (x - std::int64_t(dp[j]) * ways(r - a, c - b)) % mod;
    }
    dp[i] = static_cast<int>((x + mod) % mod);
  }
  return dp.back();
}
} // namespace eez::daily::board
