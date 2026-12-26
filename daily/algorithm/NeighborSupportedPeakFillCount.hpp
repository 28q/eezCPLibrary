#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedPeakFillCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedPeakFillCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int neighbor_supported_peak_fill_count(const std::vector<std::optional<int>> &a, int v,
                                              int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (v <= 0 || mod <= 0) {
    throw std::invalid_argument("invalid alphabet or modulus");
  }
  if (v > 1000000) {
    throw std::length_error("alphabet too large");
  }
  for (auto x : a) {
    if (x && (*x < 0 || *x >= v)) {
      throw std::invalid_argument("invalid fixed height");
    }
  }
  if (a.empty()) {
    return 1 % mod;
  }
  using L = std::int64_t;
  std::vector<int> need(v), good(v), n2(v), g2(v);
  for (int x = 0; x < v; ++x) {
    if (!a[0] || *a[0] == x) {
      need[x] = 1 % mod;
    }
  }
  for (int i = 1; i < (int)a.size(); ++i) {
    int left = 0, right = 0;
    for (int s : good) {
      right = (int)((L(right) + s) % mod);
    }
    for (int x = 0; x < v; ++x) {
      right -= good[x];
      if (right < 0) {
        right += mod;
      }
      bool allow = !a[i] || *a[i] == x;
      n2[x] = allow ? left : 0;
      g2[x] = allow ? (int)((L(right) + good[x] + need[x]) % mod) : 0;
      left = (int)((L(left) + need[x] + good[x]) % mod);
    }
    need.swap(n2);
    good.swap(g2);
  }
  int result = 0;
  for (int x : good) {
    result = (int)((L(result) + x) % mod);
  }
  return result;
}
} // namespace eez::daily
