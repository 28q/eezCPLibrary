// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SelectedSubarraySumBitAnd.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SelectedSubarraySumBitAnd.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SelectedSumBitAnd {
  std::uint64_t mask;
  std::vector<std::pair<int, int>> intervals;
};
inline SelectedSumBitAnd selected_subarray_sum_bit_and(const std::vector<int> &a, std::size_t k) {
  using U = std::uint64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k == 0 || k > U(n) * (n + 1) / 2) {
    throw std::invalid_argument("invalid selection size");
  }
  std::vector<U> pre(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative input");
    }
    pre[i + 1] = pre[i] + U(a[i]);
  }
  std::vector<U> sums;
  for (int r = 1; r <= n; ++r) {
    for (int l = 0; l < r; ++l) {
      sums.push_back(pre[r] - pre[l]);
    }
  }
  U mask = 0;
  for (int b = int(std::bit_width(pre[n])) - 1; b >= 0; --b) {
    U z = mask | (U(1) << b);
    if (std::size_t(std::count_if(sums.begin(), sums.end(), [&](U s) { return (s & z) == z; })) >=
        k) {
      mask = z;
    }
  }
  SelectedSumBitAnd q{mask, {}};
  for (int r = 1; r <= n && q.intervals.size() < k; ++r) {
    for (int l = 0; l < r && q.intervals.size() < k; ++l) {
      if (((pre[r] - pre[l]) & mask) == mask) {
        q.intervals.emplace_back(l, r);
      }
    }
  }
  return q;
}
} // namespace eez::daily
