// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedColorRookCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedColorRookCounts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int separated_color_rook_counts(int h, int w, int black, int white) {
  if (h < 0 || h > 50 || w < 0 || w > 50 || black < 0 || white < 0) {
    throw std::invalid_argument("dimensions");
  }
  if (black > h * w || white > h * w - black) {
    return 0;
  }
  constexpr int P = 998244353;
  using L = std::int64_t;
  int n = std::max({h, w, h * w});
  std::vector<L> f(n + 1, 1), inv(n + 1, 1);
  for (int i = 1; i <= n; ++i) {
    f[i] = f[i - 1] * i % P;
  }
  L x = f[n], v = 1;
  for (int e = P - 2; e; e /= 2) {
    if (e % 2) {
      v = v * x % P;
    }
    x = x * x % P;
  }
  inv[n] = v;
  for (int i = n; i > 0; --i) {
    inv[i - 1] = inv[i] * i % P;
  }
  auto choose = [&](int u, int k) -> L {
    return k < 0 || k > u ? 0 : f[u] * inv[k] % P * inv[u - k] % P;
  };
  L ans = 0;
  for (int r = 0; r <= h; ++r) {
    for (int c = 0; c <= w; ++c) {
      if (r * c < black) {
        continue;
      }
      L onto = 0;
      for (int i = 0; i <= r; ++i) {
        for (int j = 0; j <= c; ++j) {
          L z = choose(r, i) * choose(c, j) % P * choose(i * j, black) % P;
          if ((r - i + c - j) % 2) {
            onto -= z;
          } else {
            onto += z;
          }
        }
      }
      onto = (onto % P + P) % P;
      L z = choose(h, r) * choose(w, c) % P * onto % P * choose((h - r) * (w - c), white) % P;
      ans = (ans + z) % P;
    }
  }
  return ans;
}
} // namespace eez::daily::board
