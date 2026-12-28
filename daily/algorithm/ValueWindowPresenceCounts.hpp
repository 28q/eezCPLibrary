// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueWindowPresenceCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueWindowPresenceCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::map<int, int> value_window_presence_counts(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k < 1 || k > n) {
    throw std::invalid_argument("invalid window");
  }
  std::map<int, int> past, out;
  for (int i = 0; i < n; ++i) {
    int l = std::max(0, i - k + 1), r = std::min(n - k, i) + 1;
    auto &p = past[a[i]];
    out[a[i]] += std::max(0, r - std::max(l, p));
    p = r;
  }
  return out;
}
} // namespace eez::daily
