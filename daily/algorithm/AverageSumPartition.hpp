// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageSumPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AverageSumPartition.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AverageSumPartitionPlan {
  long double score;
  std::vector<int> cuts;
};
inline AverageSumPartitionPlan average_sum_partition(const std::vector<int> &a, int k,
                                                     bool at_most = false) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if ((n > 0 && k <= 0) || k < 0 || k > n) {
    throw std::invalid_argument("invalid part count");
  }
  if (!n) {
    return {0, {0}};
  }
  std::vector<I> p(n + 1);
  for (int i = 0; i < n; ++i) {
    p[i + 1] = p[i] + a[i];
  }
  long double neg = -std::numeric_limits<long double>::infinity();
  std::vector<long double> dp(n + 1, neg);
  dp[0] = 0;
  std::vector<std::vector<int>> par(k + 1, std::vector<int>(n + 1, -1));
  long double best = neg;
  int used = 0;
  for (int j = 1; j <= k; ++j) {
    std::vector<long double> w(n + 1, neg);
    for (int r = j; r <= n; ++r) {
      for (int l = j - 1; l < r; ++l) {
        long double z = dp[l] + static_cast<long double>(p[r] - p[l]) / (r - l);
        if (z > w[r]) {
          w[r] = z;
          par[j][r] = l;
        }
      }
    }
    dp.swap(w);
    if ((at_most || j == k) && dp[n] > best) {
      best = dp[n];
      used = j;
    }
  }
  std::vector<int> cuts{n};
  for (int j = used; j > 0; --j) {
    cuts.push_back(par[j][cuts.back()]);
  }
  std::reverse(cuts.begin(), cuts.end());
  return {best, cuts};
}
} // namespace eez::daily
