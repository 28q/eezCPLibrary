// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitPartitionProductPrefixes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DigitPartitionProductPrefixes.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> digit_partition_product_prefixes(const std::vector<int> &digits,
                                                         int radix = 10, int mod = 998244353) {
  if (radix < 2 || mod < 1) {
    throw std::invalid_argument("invalid radix or modulus");
  }
  std::int64_t end = 0, sum = 1 % mod;
  std::vector<int> out;
  for (int x : digits) {
    if (x < 0 || x >= radix) {
      throw std::invalid_argument("digit outside radix");
    }
    end = ((end * radix) % mod + sum * x) % mod;
    out.push_back(int(end));
    sum = (sum + end) % mod;
  }
  return out;
}
} // namespace eez::daily
