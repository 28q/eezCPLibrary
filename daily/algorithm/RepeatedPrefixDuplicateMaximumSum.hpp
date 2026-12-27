// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t repeated_prefix_duplicate_maximum_sum(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size(), largest = 0, twice = 0, last = -1;
  std::set<int> seen;
  I total = 0;
  auto add = [&](I v) {
    if (v > std::numeric_limits<I>::max() - total) {
      throw std::overflow_error("total");
    }
    total += v;
  };
  for (int i = 0; i < n; ++i) {
    int x = a[i];
    if (x < 0) {
      throw std::invalid_argument("negative value");
    }
    if (!seen.insert(x).second) {
      largest = std::max(largest, x);
    }
    if (last == largest) {
      twice = largest;
    }
    last = largest;
    add(x);
    add(largest);
    add(I(n - i) * twice);
  }
  return total;
}
} // namespace eez::daily
