// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdOverflowResetSubarrays.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdOverflowResetSubarrays.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OverflowResetSubarrayCounts {
  std::int64_t total = 0;
  std::vector<int> from;
};
inline OverflowResetSubarrayCounts threshold_overflow_reset_subarrays(const std::vector<int> &a,
                                                                      std::int64_t limit) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (limit < 0) {
    throw std::invalid_argument("negative threshold");
  }
  int n = (int)a.size();
  std::vector<std::int64_t> p(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative score");
    }
    p[i + 1] = p[i] + a[i];
  }
  std::vector<int> first(n);
  int r = 0;
  for (int l = 0; l < n; ++l) {
    r = std::max(l, r);
    while (r < n && p[r + 1] - p[l] <= limit) {
      ++r;
    }
    first[l] = r;
  }
  OverflowResetSubarrayCounts out;
  out.from.resize(n);
  int positive = n;
  for (int l = n - 1; l >= 0; --l) {
    if (a[l] > 0) {
      positive = l;
    }
    int j = first[l];
    out.from[l] = std::max(0, j - positive) + (j + 1 < n ? out.from[j + 1] : 0);
    out.total += out.from[l];
  }
  return out;
}
} // namespace eez::daily
