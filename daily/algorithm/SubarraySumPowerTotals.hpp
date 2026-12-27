// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumPowerTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumPowerTotals.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> subarray_sum_power_totals(const std::vector<int> &a, int k) {
  using I = std::int64_t;
  constexpr I mod = 998244353;
  if (k < 0) {
    throw std::invalid_argument("negative power");
  }
  if (std::max<std::size_t>(a.size(), std::size_t(k)) >
      std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("dimension too large");
  }
  std::vector<I> choose(k + 1), old(k + 1), powers(k + 1);
  choose[0] = 1;
  for (int i = 1; i <= k; ++i) {
    for (int j = i; j; --j) {
      choose[j] = (choose[j] + choose[j - 1]) % mod;
    }
  }
  old[0] = 1;
  powers[0] = 1;
  I s = 0;
  std::vector<int> out;
  for (int x : a) {
    s = (s + x % mod + mod) % mod;
    for (int j = 1; j <= k; ++j) {
      powers[j] = powers[j - 1] * s % mod;
    }
    I z = 0;
    for (int j = 0; j <= k; ++j) {
      I c = choose[j] * powers[k - j] % mod * old[j] % mod;
      z = (z + (j % 2 ? mod - c : c)) % mod;
    }
    out.push_back(int(z));
    for (int j = 0; j <= k; ++j) {
      old[j] = (old[j] + powers[j]) % mod;
    }
  }
  return out;
}
} // namespace eez::daily
