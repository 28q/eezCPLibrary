// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpectedMarkedBounds.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpectedMarkedBounds.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int expected_marked_bounds(int h, int w, int k) {
  constexpr std::int64_t p = 998244353;
  if (h <= 0 || w <= 0 || std::int64_t(h) * w >= p || k < 1 || k > h * w) {
    throw std::invalid_argument("size or count");
  }
  int n = h * w;
  auto power = [](std::int64_t a, std::int64_t e) {
    std::int64_t v = 1;
    while (e) {
      if (e & 1) {
        v = v * a % p;
      }
      a = a * a % p;
      e >>= 1;
    }
    return v;
  };
  std::vector<int> fact(n + 1), inv(n + 1);
  fact[0] = 1;
  for (int i = 1; i <= n; ++i) {
    fact[i] = std::int64_t(fact[i - 1]) * i % p;
  }
  inv[n] = power(fact[n], p - 2);
  for (int i = n; i; --i) {
    inv[i - 1] = std::int64_t(inv[i]) * i % p;
  }
  auto choose = [&](int m) -> std::int64_t {
    if (m < k) {
      return 0;
    }
    return std::int64_t(fact[m]) * inv[k] % p * inv[m - k] % p;
  };
  std::int64_t sum = 0;
  constexpr int bin[] = {1, 2, 1};
  for (int y = 1; y <= h; ++y) {
    for (int x = 1; x <= w; ++x) {
      std::int64_t count = 0;
      for (int a = 0; a <= 2; ++a) {
        for (int b = 0; b <= 2; ++b) {
          auto v = choose(std::max(y - a, 0) * std::max(x - b, 0)) * bin[a] * bin[b];
          count += ((a + b) & 1) ? -v : v;
        }
      }
      count = (count % p + p) % p;
      sum = (sum + count * (y * x) % p * (h - y + 1) % p * (w - x + 1)) % p;
    }
  }
  return static_cast<int>(sum * power(choose(n), p - 2) % p);
}
} // namespace eez::daily::board
