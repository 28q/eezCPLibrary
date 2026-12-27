// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductEqualsPairedSumCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProductEqualsPairedSumCount.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::int64_t product_equals_paired_sum_count(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  for (auto [x, y] : a) {
    if (x <= 0 || y <= 0 || y > n) {
      throw std::invalid_argument("invalid pair components");
    }
  }
  I pairs = 0;
  std::vector<int> freq(n + 1);
  for (int x = 1; x <= 2 * n / x; ++x) {
    std::fill(freq.begin(), freq.end(), 0);
    bool present = false;
    for (auto [p, b] : a) {
      if (p == x) {
        present = true;
        int other = x * x - b;
        if (other > 0 && other <= n) {
          pairs += freq[other];
        }
        ++freq[b];
      }
    }
    if (!present) {
      continue;
    }
    for (auto [p, b] : a) {
      if (p > x) {
        I other = I(x) * p - b;
        if (other > 0 && other <= n) {
          pairs += freq[static_cast<std::size_t>(other)];
        }
      }
    }
  }
  return pairs;
}
} // namespace eez::daily
