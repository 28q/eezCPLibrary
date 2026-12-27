// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumMinusPeak.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumMinusPeak.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SumMinusPeakResult {
  std::int64_t score;
  int l, r;
};
inline std::optional<SumMinusPeakResult> subarray_sum_minus_peak(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return std::nullopt;
  }
  using I = std::int64_t;
  using P = std::pair<I, int>;
  struct Bounds {
    P low, high;
  };
  auto merge = [](Bounds a, Bounds b) {
    return Bounds{std::min(a.low, b.low), std::max(a.high, b.high)};
  };
  std::vector<Bounds> v;
  I sum = 0;
  v.push_back({{0, 0}, {0, 0}});
  int n = int(a.size());
  for (int i = 0; i < n; ++i) {
    sum += a[i];
    v.push_back({{sum, i + 1}, {sum, i + 1}});
  }
  SegmentTree<Bounds, decltype(merge)> tree(
      std::move(v), {{std::numeric_limits<I>::max(), 0}, {std::numeric_limits<I>::min(), 0}},
      merge);
  std::vector<int> st;
  SumMinusPeakResult best{0, 0, 1};
  for (int i = 0; i <= n; ++i) {
    while (!st.empty() && (i == n || a[st.back()] <= a[i])) {
      int k = st.back();
      st.pop_back();
      int L = st.empty() ? 0 : st.back() + 1;
      auto left = tree.fold(L, k + 1).low, right = tree.fold(k + 1, i + 1).high;
      I score = right.first - left.first - a[k];
      if (score > best.score) {
        best = {score, left.second, right.second};
      }
    }
    if (i < n) {
      st.push_back(i);
    }
  }
  return best;
}
} // namespace eez::daily
