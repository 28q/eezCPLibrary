// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalInjectionPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalInjectionPairs.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int unequal_injection_pairs(int n, int m) {
  using I = std::int64_t;
  constexpr int P = 1000000007;
  if (n < 0 || n > m || m >= P) {
    throw std::invalid_argument("invalid injection lengths");
  }
  std::vector<int> fall(n + 1, 1), inv(n + 1);
  if (n) {
    inv[1] = 1;
  }
  for (int j = 1; j <= n; ++j) {
    fall[j] = int(I(fall[j - 1]) * (m - n + j) % P);
    if (j >= 2) {
      inv[j] = int(P - I(P / j) * inv[P % j] % P);
    }
  }
  I choose = 1, sum = 0;
  for (int j = 0; j <= n; ++j) {
    sum = (sum + (j % 2 ? -1 : 1) * choose * fall[n - j]) % P;
    if (j < n) {
      choose = choose * (n - j) % P * inv[j + 1] % P;
    }
  }
  return int((sum + P) % P * fall[n] % P);
}
} // namespace eez::daily
