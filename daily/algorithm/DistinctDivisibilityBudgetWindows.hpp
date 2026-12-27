// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctDivisibilityBudgetWindows.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctDivisibilityBudgetWindows.hpp.html
#pragma once
#include "../string/SuffixIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t distinct_divisibility_budget_windows(const std::vector<int> &a, int k, int p) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0 || p <= 0) {
    throw std::invalid_argument("invalid budget or divisor");
  }
  const int n = int(a.size());
  if (!n) {
    return 0;
  }
  std::vector<int> width(n);
  int r = 0, used = 0;
  for (int l = 0; l < n; ++l) {
    while (r < n && used + (a[r] % p == 0) <= k) {
      used += a[r++] % p == 0;
    }
    width[l] = r - l;
    if (r > l) {
      used -= a[l] % p == 0;
    } else {
      ++r;
    }
  }
  SuffixIndex idx{std::span<const int>(a)};
  auto sa = idx.suffix_array();
  auto lcp = idx.adjacent_lcp();
  std::int64_t ans = 0;
  for (int j = 0; j < n; ++j) {
    ans += std::max(0, width[sa[j]] - (j ? lcp[j - 1] : 0));
  }
  return ans;
}
} // namespace eez::daily
