// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedSubsetSumTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedSubsetSumTotals.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> nested_subset_sum_totals(const std::vector<int> &a, int s,
                                                 int mod = 998244353) {
  using I = std::int64_t;
  if (s < 0 || mod <= 0) {
    throw std::invalid_argument("invalid sum or modulus");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2) ||
      s > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("knapsack too large");
  }
  std::vector<int> v(s + 1);
  v[0] = 1 % mod;
  I empty = v[0];
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative weight");
    }
    for (int j = s; j >= 0; --j) {
      v[j] = int((2 * I(v[j]) + (j >= x ? v[j - x] : 0)) % mod);
    }
    empty = empty * 2 % mod;
  }
  v[0] = int((v[0] - empty + mod) % mod);
  return v;
}
} // namespace eez::daily
