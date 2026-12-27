// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingDrawRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingDrawRewards.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> increasing_draw_rewards(const std::vector<int> &a) {
  using I = std::int64_t;
  constexpr int m = 998244353;
  if (a.empty() || a.size() >= m) {
    throw std::invalid_argument("invalid die");
  }
  int n = int(a.size());
  I inv = 1, b = n;
  for (int e = m - 2; e; e /= 2, b = b * b % m) {
    if (e % 2) {
      inv = inv * b % m;
    }
  }
  std::vector<int> v(n + 1);
  I sum = 0;
  for (int i = n - 1; i >= 0; --i) {
    sum = (sum + v[i + 1] + a[i]) % m;
    if (sum < 0) {
      sum += m;
    }
    v[i] = int(sum * inv % m);
  }
  return v;
}
} // namespace eez::daily
