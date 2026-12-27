// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrdinalDivisiblePartitions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrdinalDivisiblePartitions.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> ordinal_divisible_partitions(const std::vector<std::int64_t> &a,
                                                     int mod = 1000000007) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  int n = (int)a.size();
  std::vector<int> prev(n + 1), out(n + 1);
  prev[0] = 1 % mod;
  out[0] = n ? 0 : prev[0];
  for (int k = 1; k <= n; ++k) {
    std::vector<int> next(n + 1), bin(k);
    int rem = 0;
    for (int i = 0; i < n; ++i) {
      bin[rem] = int((std::int64_t(bin[rem]) + prev[i]) % mod);
      auto z = a[i] % k;
      rem = int((std::int64_t(rem) + z + k) % k);
      next[i + 1] = bin[rem];
    }
    out[k] = next[n];
    prev.swap(next);
  }
  return out;
}
} // namespace eez::daily
