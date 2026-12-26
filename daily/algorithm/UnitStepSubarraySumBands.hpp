#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitStepSubarraySumBands.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitStepSubarraySumBands.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::int64_t, std::int64_t>>
unit_step_subarray_sum_bands(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  using P = std::pair<I, I>;
  const int n = static_cast<int>(a.size());
  int k = n;
  for (int i = 0; i < n; ++i) {
    if (a[i] != 1 && a[i] != -1) {
      if (k != n) {
        throw std::invalid_argument("multiple non-unit steps");
      }
      k = i;
    }
  }
  I mn = 0, mx = 0;
  auto block = [&](int l, int r) {
    I lo = 0, hi = 0;
    for (int i = l; i < r; ++i) {
      lo = std::min<I>(0, lo + a[i]);
      hi = std::max<I>(0, hi + a[i]);
      mn = std::min(mn, lo);
      mx = std::max(mx, hi);
    }
    return P{lo, hi};
  };
  auto left = block(0, k);
  if (k == n) {
    return {{mn, mx}};
  }
  block(k + 1, n);
  I p = 0, lo = 0, hi = 0;
  for (int i = k + 1; i < n; ++i) {
    p += a[i];
    lo = std::min(lo, p);
    hi = std::max(hi, p);
  }
  P x{mn, mx}, y{left.first + a[k] + lo, left.second + a[k] + hi};
  if (x.first > y.first) {
    std::swap(x, y);
  }
  if (y.first <= x.second + 1) {
    return {{x.first, std::max(x.second, y.second)}};
  }
  return {x, y};
}
} // namespace eez::daily
