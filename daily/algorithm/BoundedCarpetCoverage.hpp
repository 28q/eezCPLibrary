#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCarpetCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCarpetCoverage.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t minimum_uncovered_carpet_weight(const std::vector<int> &weight,
                                                    int carpet_count, int max_length) {
  if (carpet_count < 0 || max_length < 1 ||
      std::any_of(weight.begin(), weight.end(), [](int x) { return x < 0; })) {
    throw std::invalid_argument("invalid carpet input");
  }
  if (weight.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many cells");
  }
  const int n = static_cast<int>(weight.size());
  if (carpet_count >= n / max_length + (n % max_length != 0)) {
    return 0;
  }
  std::vector<std::int64_t> old(n + 1), next(n + 1);
  old[0] = 0;
  for (int i = 0; i < n; ++i) {
    old[i + 1] = old[i] + weight[i];
  }
  for (int j = 0; j < carpet_count; ++j) {
    next[0] = 0;
    for (int i = 1; i <= n; ++i) {
      next[i] = std::min(next[i - 1] + weight[i - 1], old[std::max(0, i - max_length)]);
    }
    next.swap(old);
  }
  return old[n];
}
} // namespace eez::daily
