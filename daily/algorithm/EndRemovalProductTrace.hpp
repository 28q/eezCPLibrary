// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndRemovalProductTrace.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalProductTrace.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {
inline std::vector<int> end_removal_product_trace(const std::vector<int> &a, std::string_view sides,
                                                  int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (sides.size() != a.size() || mod <= 0) {
    throw std::invalid_argument("directions or modulus");
  }
  int n = int(a.size()), l = 0, r = n;
  std::vector<int> z(n);
  for (int i = 0; i < n; ++i) {
    if (sides[i] == 'L') {
      z[i] = a[l++];
    } else if (sides[i] == 'R') {
      z[i] = a[--r];
    } else {
      throw std::invalid_argument("invalid direction");
    }
  }
  std::int64_t product = 1 % mod;
  for (int i = n - 1; i >= 0; --i) {
    product = product * z[i] % mod;
    if (product < 0) {
      product += mod;
    }
    z[i] = int(product);
  }
  return z;
}
} // namespace eez::daily
