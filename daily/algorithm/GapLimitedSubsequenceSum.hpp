// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GapLimitedSubsequenceSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GapLimitedSubsequenceSum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct GapLimitedSum {
  std::int64_t sum;
  std::vector<int> indices;
};
inline std::optional<GapLimitedSum> gap_limited_subsequence_sum(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative gap");
  }
  if (a.empty()) {
    return std::nullopt;
  }
  int n = (int)a.size(), end = 0;
  std::vector<std::int64_t> dp(n);
  std::vector<int> from(n, -1);
  std::deque<int> q;
  for (int i = 0; i < n; ++i) {
    while (!q.empty() && q.front() < i - k) {
      q.pop_front();
    }
    dp[i] = a[i];
    if (!q.empty() && dp[q.front()] > 0) {
      from[i] = q.front();
      dp[i] += dp[from[i]];
    }
    if (dp[i] > dp[end]) {
      end = i;
    }
    while (!q.empty() && dp[q.back()] <= dp[i]) {
      q.pop_back();
    }
    q.push_back(i);
  }
  GapLimitedSum all{dp[end], {}};
  for (int i = end; i >= 0; i = from[i]) {
    all.indices.push_back(i);
  }
  std::reverse(all.indices.begin(), all.indices.end());
  return all;
}
} // namespace eez::daily
