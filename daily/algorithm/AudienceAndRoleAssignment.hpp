// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AudienceAndRoleAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AudienceAndRoleAssignment.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t>
audience_and_role_assignment(const std::vector<int> &a, const std::vector<std::vector<int>> &roles,
                             int p, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (p < 0 || p > 19 || k < 0 || a.size() != roles.size()) {
    throw std::invalid_argument("invalid assignment dimensions");
  }
  int n = int(a.size());
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0 || (int)roles[i].size() != p) {
      throw std::invalid_argument("invalid candidate");
    }
    for (int s : roles[i]) {
      if (s < 0) {
        throw std::invalid_argument("negative role value");
      }
    }
  }
  if (p > n) {
    return std::nullopt;
  }
  std::vector<int> order(n);
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(), [&](int x, int y) { return a[x] > a[y]; });
  using I = std::int64_t;
  int states = 1 << p;
  std::vector<I> dp(states, -1);
  dp[0] = 0;
  for (int j = 0; j < n; ++j) {
    int v = order[j];
    for (int mask = states - 1; mask >= 0; --mask) {
      I best = dp[mask];
      if (best >= 0 && j - std::popcount((unsigned)mask) < k) {
        best += a[v];
      }
      for (unsigned bits = (unsigned)mask; bits; bits &= bits - 1) {
        int i = std::countr_zero(bits);
        I prev = dp[mask ^ (1 << i)];
        if (prev >= 0) {
          best = std::max(best, prev + roles[v][i]);
        }
      }
      dp[mask] = best;
    }
  }
  return dp.back();
}
} // namespace eez::daily
