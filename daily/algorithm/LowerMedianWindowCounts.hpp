// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerMedianWindowCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LowerMedianWindowCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> lower_median_window_counts(const std::vector<int> &a, int target) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<int> out(n);
  auto pass = [&](bool strict) {
    std::vector<int> freq(2 * n + 3);
    int p = n + 1, smaller = 0;
    freq[p] = 1;
    for (int i = 0; i < n; ++i) {
      bool positive = strict ? a[i] > target : a[i] >= target;
      if (positive) {
        smaller += freq[p];
        ++p;
      } else {
        --p;
        smaller -= freq[p];
      }
      out[i] += strict ? -smaller : smaller;
      ++freq[p];
    }
  };
  pass(false);
  pass(true);
  return out;
}
} // namespace eez::daily
