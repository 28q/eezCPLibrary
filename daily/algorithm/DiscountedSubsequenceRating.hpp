// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscountedSubsequenceRating.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountedSubsequenceRating.hpp.html
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DiscountedSubsequenceRating {
  long double rating;
  int count;
};
inline DiscountedSubsequenceRating discounted_subsequence_rating(const std::vector<int> &a,
                                                                 long double decay = 0.9L,
                                                                 long double penalty = 1200.L) {
  if (a.empty() || !(decay >= 0 && decay <= 1 && penalty >= 0 && penalty <= 1e12L)) {
    throw std::invalid_argument("invalid rating rule");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many ratings");
  }
  int n = int(a.size()), seen = 0;
  std::vector<long double> v(n + 1, -std::numeric_limits<long double>::infinity());
  v[0] = 0;
  for (int x : a) {
    ++seen;
    for (int k = seen; k > 0; --k) {
      v[k] = std::max(v[k], decay * v[k - 1] + x);
    }
  }
  DiscountedSubsequenceRating q{-std::numeric_limits<long double>::infinity(), 0};
  long double denom = 0;
  for (int k = 1; k <= n; ++k) {
    denom = decay * denom + 1;
    long double s = v[k] / denom - penalty / std::sqrt((long double)k);
    if (s > q.rating) {
      q = {s, k};
    }
  }
  return q;
}
} // namespace eez::daily
