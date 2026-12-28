// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GapRatioQuadruples.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GapRatioQuadruples.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t gap_ratio_quadruples(const std::vector<int> &a, int gap = 2) {
  if (gap < 1) {
    throw std::invalid_argument("positive index gap required");
  }
  if (a.size() > 100000) {
    throw std::length_error("exact count limited to 100000 entries");
  }
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("positive values required");
    }
  }
  int n = int(a.size());
  if (gap > n / 3) {
    return 0;
  }
  auto key = [](int x, int y) {
    int g = std::gcd(x, y);
    return std::pair{x / g, y / g};
  };
  std::map<std::pair<int, int>, std::uint64_t> freq;
  std::uint64_t out = 0;
  for (int r = 2 * gap; r + gap < n; ++r) {
    int q = r - gap;
    for (int p = 0; p + gap <= q; ++p) {
      ++freq[key(a[p], a[q])];
    }
    for (int s = r + gap; s < n; ++s) {
      auto it = freq.find(key(a[s], a[r]));
      if (it != freq.end()) {
        out += it->second;
      }
    }
  }
  return out;
}
} // namespace eez::daily
