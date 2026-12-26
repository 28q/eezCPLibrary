// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWidthLimitedStripCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLimitedStripCuts.hpp.html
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
inline std::optional<std::vector<int>> minimum_width_limited_strip_cuts(const std::vector<int> &a,
                                                                        int min_length,
                                                                        std::int64_t max_spread) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (min_length < 1 || max_spread < 0) {
    throw std::invalid_argument("invalid bounds");
  }
  int n = (int)a.size();
  std::vector<int> dp(n + 1, n + 1), prev(n + 1, -1);
  dp[0] = 0;
  std::deque<int> up, down, cut;
  int l = 0;
  for (int i = 0; i < n; ++i) {
    while (!up.empty() && a[up.back()] <= a[i]) {
      up.pop_back();
    }
    while (!down.empty() && a[down.back()] >= a[i]) {
      down.pop_back();
    }
    up.push_back(i);
    down.push_back(i);
    while (static_cast<std::int64_t>(a[up.front()]) - a[down.front()] > max_spread) {
      if (up.front() == l) {
        up.pop_front();
      }
      if (down.front() == l) {
        down.pop_front();
      }
      ++l;
    }
    int j = i + 1 - min_length;
    if (j >= l && dp[j] <= n) {
      while (!cut.empty() && dp[cut.back()] >= dp[j]) {
        cut.pop_back();
      }
      cut.push_back(j);
    }
    while (!cut.empty() && cut.front() < l) {
      cut.pop_front();
    }
    if (!cut.empty()) {
      prev[i + 1] = cut.front();
      dp[i + 1] = 1 + dp[cut.front()];
    }
  }
  if (dp[n] > n) {
    return std::nullopt;
  }
  std::vector<int> out;
  for (int i = n; i > 0; i = prev[i]) {
    out.push_back(i);
  }
  std::reverse(out.begin(), out.end());
  return out;
}
} // namespace eez::daily
