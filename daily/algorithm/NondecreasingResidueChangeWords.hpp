// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingResidueChangeWords.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingResidueChangeWords.hpp.html
#pragma once
#include "../math/ModInt.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int nondecreasing_residue_change_words(int n, int upper) {
  constexpr int mod = 998244353;
  using M = ModInt<mod>;
  if (n < 1 || upper < 0) {
    throw std::invalid_argument("invalid length or cap");
  }
  if (n == 1) {
    return int(M(std::int64_t(upper) + 1).value());
  }
  int d = n - 1;
  if (d > upper) {
    return 0;
  }
  int maxbin = int(std::int64_t(d) + (upper - d) / 3);
  if (maxbin >= mod) {
    throw std::length_error("factorial bound reaches modulus");
  }
  std::vector<M> fact(maxbin + 1, 1), inv(maxbin + 1);
  for (int i = 1; i <= maxbin; ++i) {
    fact[i] = fact[i - 1] * M(i);
  }
  inv[maxbin] = fact[maxbin].inv();
  for (int i = maxbin; i >= 1; --i) {
    inv[i - 1] = inv[i] * M(i);
  }
  auto choose = [&](int a, int b) { return b < 0 || b > a ? M(0) : fact[a] * inv[b] * inv[a - b]; };
  M total = 0;
  for (int h = 0; h <= std::min(d, upper - d); ++h) {
    int rem = upper - d - h, t = rem / 3;
    M ways = M(std::int64_t(rem) + 1) * choose(t + d, d) - M(3) * M(d) * choose(t + d, d + 1);
    total += choose(d, h) * ways;
  }
  return int(total.value());
}
} // namespace eez::daily
