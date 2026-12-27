#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMaximumSubarrayFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMaximumSubarrayFill.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::int64_t>>
prescribed_maximum_subarray_fill(const std::vector<std::optional<int>> &a, std::int64_t target) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  if (target < -1000000000000000000LL || target > 1000000000000000000LL) {
    throw std::invalid_argument("target exceeds supported domain");
  }
  if (a.empty()) {
    return std::nullopt;
  }
  int n = (int)a.size(), free = -1;
  L plus = 0, carry = 0, top = std::numeric_limits<L>::min();
  for (int i = 0; i < n; ++i) {
    if (!a[i]) {
      free = i;
      carry = 0;
      continue;
    }
    plus += std::max(0, *a[i]);
    carry = std::max<L>(0, carry) + *a[i];
    top = std::max(top, carry);
  }
  if (top > target || (free < 0 && top != target)) {
    return std::nullopt;
  }
  L barrier = -(plus + (target < 0 ? -target : target) + 1);
  std::vector<L> v;
  for (auto x : a) {
    v.push_back(x ? L(*x) : barrier);
  }
  if (top < target) {
    L s = 0, l = 0, r = 0;
    for (int i = free - 1; i >= 0 && a[i]; --i) {
      s += *a[i];
      l = std::max(l, s);
    }
    s = 0;
    for (int i = free + 1; i < n && a[i]; ++i) {
      s += *a[i];
      r = std::max(r, s);
    }
    v[free] = target - l - r;
  }
  return v;
}
} // namespace eez::daily
