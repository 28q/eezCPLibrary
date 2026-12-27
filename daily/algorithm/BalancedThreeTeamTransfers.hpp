// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedThreeTeamTransfers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedThreeTeamTransfers.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<int> balanced_three_team_transfers(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  I total = 0;
  int high = 0;
  for (auto [t, w] : a) {
    if (t < 0 || t >= 3 || w < 0) {
      throw std::invalid_argument("invalid roster");
    }
    total += w;
    high = std::max(high, w);
  }
  if (total % 3 || high > total / 3) {
    return std::nullopt;
  }
  if (total / 3 > 2000) {
    throw std::length_error("team target beyond dense DP domain");
  }
  int S = int(total / 3), size = S + 1, inf = int(a.size()) + 1;
  std::vector<int> dp(size * size, inf);
  dp[0] = 0;
  int sum = 0;
  for (auto [old, w] : a) {
    std::vector<int> next(dp.size(), inf);
    for (int l = 0; l <= S; ++l) {
      for (int r = 0; r <= S; ++r) {
        int k = l * size + r, v = dp[k];
        if (v == inf) {
          continue;
        }
        if (l + w <= S) {
          next[k + w * size] = std::min(next[k + w * size], v + (old != 0));
        }
        if (r + w <= S) {
          next[k + w] = std::min(next[k + w], v + (old != 1));
        }
        if (sum - l - r + w <= S) {
          next[k] = std::min(next[k], v + (old != 2));
        }
      }
    }
    sum += w;
    dp.swap(next);
  }
  return dp.back() == inf ? std::optional<int>{} : std::optional<int>{dp.back()};
}
} // namespace eez::daily
