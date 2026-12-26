// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointNonnegativeRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNonnegativeRetention.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct NonnegativeRetentionPlan {
  int kept = 0;
  std::vector<std::pair<int, int>> blocks;
};
inline NonnegativeRetentionPlan disjoint_nonnegative_retention(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  using P = std::pair<int, int>;
  int n = (int)a.size();
  std::vector<I> s(n + 1);
  for (int i = 0; i < n; ++i) {
    s[i + 1] = s[i] + a[i];
  }
  auto keys = s;
  std::sort(keys.begin(), keys.end());
  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
  const P none{std::numeric_limits<int>::min(), -1};
  std::vector<P> bit(keys.size() + 1, none);
  std::vector<int> dp(n + 1), from(n + 1, -1);
  for (int i = 0; i <= n; ++i) {
    int k = (int)(std::lower_bound(keys.begin(), keys.end(), s[i]) - keys.begin()) + 1;
    P best = none;
    for (int j = k; j; j -= j & -j) {
      best = std::max(best, bit[j]);
    }
    if (i) {
      dp[i] = dp[i - 1];
      if (best.second >= 0 && best.first + i > dp[i]) {
        dp[i] = best.first + i;
        from[i] = best.second;
      }
    }
    P state{dp[i] - i, i};
    for (std::size_t j = k; j < bit.size(); j += j & -j) {
      bit[j] = std::max(bit[j], state);
    }
  }
  NonnegativeRetentionPlan out;
  out.kept = dp[n];
  for (int i = n; i > 0;) {
    int j = from[i];
    if (j < 0) {
      --i;
    } else {
      out.blocks.emplace_back(j, i);
      i = j;
    }
  }
  std::reverse(out.blocks.begin(), out.blocks.end());
  return out;
}
} // namespace eez::daily
