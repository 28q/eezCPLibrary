#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeletedComponentSums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DeletedComponentSums.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Remove all positions once in order. Return max(0, sum of any full surviving component).
inline std::vector<std::int64_t> deleted_component_sums(const std::vector<int> &a,
                                                        const std::vector<int> &order) {
  if (a.size() != order.size()) {
    throw std::invalid_argument("invalid deletion count");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  const int n = static_cast<int>(a.size());
  std::vector<int> left(n), right(n), on(n);
  std::vector<std::int64_t> sum(n), ans(n);
  std::multiset<std::int64_t> cur;
  for (int t = n - 1; t >= 0; --t) {
    const int i = order[t];
    if (i < 0 || i >= n || on[i]) {
      throw std::invalid_argument("order must be a permutation");
    }
    ans[t] = cur.empty() ? 0 : std::max<std::int64_t>(0, *cur.rbegin());
    int l = i, r = i;
    std::int64_t s = a[i];
    if (i && on[i - 1]) {
      l = left[i - 1];
      s += sum[l];
      cur.erase(cur.find(sum[l]));
    }
    if (i + 1 < n && on[i + 1]) {
      r = right[i + 1];
      s += sum[r];
      cur.erase(cur.find(sum[r]));
    }
    on[i] = 1;
    left[r] = l;
    right[l] = r;
    sum[l] = s;
    sum[r] = s;
    cur.insert(s);
  }
  return ans;
}
} // namespace eez::daily
