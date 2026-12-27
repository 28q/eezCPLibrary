#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCodedSubsequenceBlocks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCodedSubsequenceBlocks.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> length_coded_best(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  std::vector<int> dp(n + 1), stride(n);
  for (int i = n; i-- > 0;) {
    dp[i] = dp[i + 1];
    if (a[i] > 0 && a[i] <= n - i - 1) {
      int k = a[i] + 1;
      if (k + dp[i + k] >= dp[i]) {
        dp[i] = k + dp[i + k];
        stride[i] = k;
      }
    }
  }
  std::vector<int> ix;
  for (int i = 0; i < n;) {
    if (!stride[i]) {
      ++i;
      continue;
    }
    int end = i + stride[i];
    while (i < end) {
      ix.push_back(i++);
    }
  }
  return ix;
}
inline int length_coded_count(const std::vector<int> &a, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  int n = (int)a.size(), b = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] > 0 && a[i] <= n - 1 - i) {
      b = std::max(b, a[i]);
    }
  }
  std::vector<int> dp(b + 1);
  dp[0] = 1 % mod;
  for (int i = n; i-- > 0;) {
    int head = dp[0];
    if (a[i] > 0 && a[i] <= std::min(b, n - i - 1)) {
      head = (int)((std::int64_t(head) + dp[a[i]]) % mod);
    }
    for (int k = std::min(b, n - i); k > 0; --k) {
      dp[k] = (int)((std::int64_t(dp[k]) + dp[k - 1]) % mod);
    }
    dp[0] = head;
  }
  return dp[0] ? dp[0] - 1 : mod - 1;
}
} // namespace eez::daily
