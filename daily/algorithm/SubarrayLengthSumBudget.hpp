// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayLengthSumBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayLengthSumBudget.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t subarray_length_sum_budget(const std::vector<int> &a, std::int64_t threshold) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int l = 0;
  I sum = 0, ways = 0;
  for (int r = 0; r < (int)a.size(); ++r) {
    if (a[r] < 0) {
      throw std::invalid_argument("negative value");
    }
    if (threshold <= 0) {
      continue;
    }
    sum += a[r];
    while (l <= r && sum > (threshold - 1) / (r - l + 1)) {
      sum -= a[l++];
    }
    ways += r - l + 1;
  }
  return ways;
}
} // namespace eez::daily
