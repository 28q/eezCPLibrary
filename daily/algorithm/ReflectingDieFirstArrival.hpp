// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingDieFirstArrival.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingDieFirstArrival.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> reflecting_die_first_arrival(int n, int m, int k) {
  using I = std::int64_t;
  constexpr int mod = 998244353;
  if (n < 1 || m < 1 || m > n || m % mod == 0 || k < 0) {
    throw std::invalid_argument("invalid die or horizon");
  }
  if (std::max(n, k) > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("walk too big");
  }
  I inv = 1, base = m % mod;
  for (int e = mod - 2; e; e /= 2, base = base * base % mod) {
    if (e % 2) {
      inv = inv * base % mod;
    }
  }
  std::vector<int> ans(k + 1), v(n);
  v[0] = 1;
  for (int t = 1; t <= k; ++t) {
    std::vector<I> d(n + 2);
    auto add = [&](int l, int r, I value) {
      if (l <= r) {
        d[l] += value;
        d[r + 1] -= value;
      }
    };
    for (int i = 0; i < n; ++i) {
      I w = v[i] * inv % mod;
      add(i + 1, std::min(n, i + m), w);
      if (i + m > n) {
        add(2 * n - (i + m), n - 1, w);
      }
    }
    I p = 0;
    for (int j = 0; j <= n; ++j) {
      p = (p + d[j]) % mod;
      if (p < 0) {
        p += mod;
      }
      if (j == n) {
        ans[t] = int(p);
      } else {
        v[j] = int(p);
      }
    }
  }
  return ans;
}
} // namespace eez::daily
