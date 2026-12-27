// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearlyEqualNeighborTransfers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NearlyEqualNeighborTransfers.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct NearlyEqualTransferPlan {
  std::int64_t moves;
  std::vector<int> target;
  std::vector<std::int64_t> flow_right;
};
inline NearlyEqualTransferPlan nearly_equal_neighbor_transfers(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.empty()) {
    return {0, {}, {}};
  }
  if (a.size() > 30000) {
    throw std::length_error("exact DP supports at most 30000 positions");
  }
  int n = int(a.size());
  I sum = std::accumulate(a.begin(), a.end(), I(0)), base = sum / n;
  int r = int(sum % n);
  if (r < 0) {
    --base;
    r += n;
  }
  constexpr I inf = std::numeric_limits<I>::max() / 2;
  std::vector<I> dp(r + 1, inf);
  dp[0] = 0;
  std::vector<std::vector<bool>> use(n, std::vector<bool>(r + 1));
  I prefix = 0;
  for (int i = 0; i < n; ++i) {
    prefix += I(a[i]) - base;
    for (int j = std::min(i + 1, r); j >= 0; --j) {
      if (j && dp[j - 1] < dp[j]) {
        dp[j] = dp[j - 1];
        use[i][j] = true;
      }
      dp[j] += prefix > j ? prefix - j : j - prefix;
    }
  }
  NearlyEqualTransferPlan out{dp[r], std::vector<int>(n, int(base)), std::vector<I>(n - 1)};
  for (int i = n - 1, j = r; i >= 0; --i) {
    if (use[i][j]) {
      ++out.target[i];
      --j;
    }
  }
  I f = 0;
  for (int i = 0; i + 1 < n; ++i) {
    f += I(a[i]) - out.target[i];
    out.flow_right[i] = f;
  }
  return out;
}
} // namespace eez::daily
