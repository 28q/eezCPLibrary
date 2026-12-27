// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueEndpointRaiseCovers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueEndpointRaiseCovers.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int unique_endpoint_raise_covers(const std::vector<int> &a, int height, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  if (a.empty()) {
    return 1 % mod;
  }
  I prev = static_cast<I>(height) - a[0];
  if (prev < 0 || prev > 1) {
    return 0;
  }
  I ways = 1 % mod;
  for (int i = 1; i < (int)a.size(); ++i) {
    I v = static_cast<I>(height) - a[i];
    if (v < 0 || v > prev + 1 || v < prev - 1) {
      return 0;
    }
    if (v == prev) {
      ways = ways * (prev + 1) % mod;
    } else if (v == prev - 1) {
      ways = ways * prev % mod;
    }
    prev = v;
  }
  return prev > 1 ? 0 : (int)ways;
}
} // namespace eez::daily
