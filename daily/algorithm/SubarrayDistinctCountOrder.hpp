// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayDistinctCountOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayDistinctCountOrder.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class SubarrayDistinctCountOrder {
  using I = std::int64_t;
  std::vector<int> a;
  int d = 0;

public:
  explicit SubarrayDistinctCountOrder(const std::vector<int> &input) {
    if (input.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    auto v = input;
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    d = int(v.size());
    a.reserve(input.size());
    for (int x : input) {
      a.push_back(int(std::lower_bound(v.begin(), v.end(), x) - v.begin()));
    }
  }
  I count_at_most(int k) const {
    if (k <= 0) {
      return 0;
    }
    I n = I(a.size());
    if (k >= d) {
      return n * (n + 1) / 2;
    }
    std::vector<int> freq(d);
    int distinct = 0, l = 0;
    I cnt = 0;
    for (int r = 0; r < n; ++r) {
      if (freq[a[r]]++ == 0) {
        ++distinct;
      }
      while (distinct > k) {
        if (--freq[a[l++]] == 0) {
          --distinct;
        }
      }
      cnt += r - l + 1;
    }
    return cnt;
  }
  std::optional<int> kth(I rank) const {
    if (rank < 1 || rank > count_at_most(d)) {
      return std::nullopt;
    }
    int l = 1, r = d;
    while (l < r) {
      int m = l + (r - l) / 2;
      if (count_at_most(m) >= rank) {
        r = m;
      } else {
        l = m + 1;
      }
    }
    return l;
  }
};
} // namespace eez::daily
