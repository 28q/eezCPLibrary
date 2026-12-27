// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveJumpExitBatches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveJumpExitBatches.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct OffsetJumpExit {
  int count = 0, last = -1;
};
inline std::vector<OffsetJumpExit>
additive_jump_exit_batches(const std::vector<int> &a,
                           const std::vector<std::pair<int, int>> &queries) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (queries.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many queries");
  }
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("nonpositive step");
    }
  }
  int n = (int)a.size(), b = 1;
  while (static_cast<std::int64_t>(b) * b < n) {
    ++b;
  }
  std::vector<std::vector<int>> bucket(b);
  std::vector<OffsetJumpExit> out(queries.size()), dp(n);
  for (int j = 0; j < (int)queries.size(); ++j) {
    auto [s, k] = queries[j];
    if (s < 0 || s >= n || k < 0) {
      throw std::invalid_argument("invalid start or offset");
    }
    if (k < b) {
      bucket[k].push_back(j);
    } else {
      for (std::int64_t i = s; i < n; i += static_cast<std::int64_t>(a[static_cast<int>(i)]) + k) {
        ++out[j].count;
        out[j].last = static_cast<int>(i);
      }
    }
  }
  for (int k = 0; k < b; ++k) {
    if (!bucket[k].empty()) {
      for (int i = n - 1; i >= 0; --i) {
        std::int64_t j = static_cast<std::int64_t>(i) + a[i] + k;
        dp[i] = j >= n ? OffsetJumpExit{1, i}
                       : OffsetJumpExit{1 + dp[static_cast<int>(j)].count,
                                        dp[static_cast<int>(j)].last};
      }
      for (int j : bucket[k]) {
        out[j] = dp[queries[j].first];
      }
    }
  }
  return out;
}
} // namespace eez::daily
