// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedInventoryRunCapWords.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedInventoryRunCapWords.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int fixed_inventory_run_cap_words(int zeros, int ones, int cap_zero, int cap_one,
                                         int mod = 1000000007) {
  if (zeros < 0 || ones < 0 || cap_zero < 0 || cap_one < 0 || mod < 1) {
    throw std::invalid_argument("invalid count, limit or modulus");
  }
  if (zeros >= std::numeric_limits<int>::max() / 2 || ones >= std::numeric_limits<int>::max() / 2) {
    throw std::length_error("inventory too large");
  }
  if (!zeros && !ones) {
    return 1 % mod;
  }
  using V = std::vector<int>;
  std::vector<V> a(zeros + 1, V(ones + 1)), b = a;
  for (int i = 1; i <= std::min(zeros, cap_zero); ++i) {
    a[i][0] = 1 % mod;
  }
  for (int j = 1; j <= std::min(ones, cap_one); ++j) {
    b[0][j] = 1 % mod;
  }
  for (int i = 1; i <= zeros; ++i) {
    for (int j = 1; j <= ones; ++j) {
      if (cap_zero) {
        std::int64_t v = std::int64_t(a[i - 1][j]) + b[i - 1][j];
        if (i > cap_zero) {
          v -= b[i - cap_zero - 1][j];
        }
        a[i][j] = int((v + mod) % mod);
      }
      if (cap_one) {
        std::int64_t v = std::int64_t(a[i][j - 1]) + b[i][j - 1];
        if (j > cap_one) {
          v -= a[i][j - cap_one - 1];
        }
        b[i][j] = int((v + mod) % mod);
      }
    }
  }
  return int((std::int64_t(a[zeros][ones]) + b[zeros][ones]) % mod);
}
} // namespace eez::daily
