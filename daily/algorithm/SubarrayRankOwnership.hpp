// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayRankOwnership.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayRankOwnership.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> subarray_rank_ownership(const std::vector<int> &a, int k) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0) {
    throw std::invalid_argument("nonpositive rank");
  }
  int n = int(a.size());
  std::vector<I> v(n);
  if (k > n) {
    return v;
  }
  std::vector<int> order(n);
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(),
            [&](int i, int j) { return a[i] == a[j] ? i < j : a[i] > a[j]; });
  std::set<int> higher;
  for (int i : order) {
    auto it = higher.lower_bound(i), u = it, z = it;
    std::vector<int> left(k + 1, -1), right(k + 1, n);
    left[0] = right[0] = i;
    for (int j = 1; j <= k && u != higher.begin(); ++j) {
      left[j] = *--u;
    }
    for (int j = 1; j <= k && z != higher.end(); ++j) {
      right[j] = *z++;
    }
    for (int j = 0; j < k; ++j) {
      v[i] += I(left[j] - left[j + 1]) * (right[k - j] - right[k - j - 1]);
    }
    higher.insert(i);
  }
  return v;
}
} // namespace eez::daily
