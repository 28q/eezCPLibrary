// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightFusionDistanceTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RightFusionDistanceTotal.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int right_fusion_distance_total(const std::vector<int> &x) {
  using I = std::int64_t;
  constexpr int mod = 1000000007;
  if (x.size() >= std::size_t(mod)) {
    throw std::length_error("n reaches modulus");
  }
  for (std::size_t i = 1; i < x.size(); ++i) {
    if (x[i] <= x[i - 1]) {
      throw std::invalid_argument("positions must strictly increase");
    }
  }
  int n = int(x.size());
  if (n < 2) {
    return 0;
  }
  std::vector<I> inv(n);
  inv[1] = 1;
  I fac = 1, h = 0, ans = 0;
  for (int j = 1; j < n; ++j) {
    if (j >= 2) {
      inv[j] = (mod - I(mod / j) * inv[mod % j] % mod) % mod;
    }
    fac = fac * j % mod;
    h = (h + inv[j]) % mod;
    ans = (ans + (I(x[j]) - x[j - 1]) % mod * h) % mod;
  }
  return int(ans * fac % mod);
}
} // namespace eez::daily
