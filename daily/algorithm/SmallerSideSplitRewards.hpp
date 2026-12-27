// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallerSideSplitRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallerSideSplitRewards.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t smaller_side_split_rewards(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  std::vector<I> pre(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] <= 0) {
      throw std::invalid_argument("nonpositive pile");
    }
    pre[i + 1] = pre[i] + a[i];
  }
  if (n < 2) {
    return 0;
  }
  std::vector<std::vector<I>> right(n + 1, std::vector<I>(n + 1));
  I ans = 0;
  for (int l = n - 1; l >= 0; --l) {
    std::vector<I> left(n + 1);
    int p = l;
    for (int r = l + 1; r <= n; ++r) {
      I total = pre[r] - pre[l], best = 0;
      while (p + 1 < r && 2 * (pre[p + 1] - pre[l]) <= total) {
        ++p;
      }
      if (p > l) {
        best = left[p];
      }
      int q = (p > l && 2 * (pre[p] - pre[l]) == total) ? p : p + 1;
      if (q < r) {
        best = std::max(best, right[q][r]);
      }
      I v = total + best;
      left[r] = std::max(left[r - 1], v);
      right[l][r] = std::max(right[l + 1][r], v);
      if (!l && r == n) {
        ans = best;
      }
    }
  }
  return ans;
}
} // namespace eez::daily
