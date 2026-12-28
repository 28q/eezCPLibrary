// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSubsequenceExtremaTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSubsequenceExtremaTotals.hpp.html
#pragma once
#include "../math/PrimeCombinatorics.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CappedExtremaTotals {
  int minimum, maximum;
};
inline CappedExtremaTotals capped_subsequence_extrema_totals(std::vector<int> a, int k) {
  constexpr int p = 1000000007;
  if (k < 0) {
    throw std::invalid_argument("negative size cap");
  }
  if (a.size() >= std::size_t(p)) {
    throw std::length_error("factorial limit reaches modulus");
  }
  if (!k || a.empty()) {
    return {0, 0};
  }
  int n = int(a.size());
  k = std::min(n, k);
  std::sort(a.begin(), a.end());
  PrimeCombinatorics bin(p, n);
  using I = std::int64_t;
  I ways = 1, lo = 0, hi = 0;
  for (int i = 0; i < n; ++i) {
    lo = (lo + I(a[n - 1 - i]) * ways) % p;
    hi = (hi + I(a[i]) * ways) % p;
    ways = (2 * ways - bin.choose(i, k - 1) + p) % p;
  }
  return {int((lo + p) % p), int((hi + p) % p)};
}
} // namespace eez::daily
