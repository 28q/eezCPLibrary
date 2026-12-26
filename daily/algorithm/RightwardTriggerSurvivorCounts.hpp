// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightwardTriggerSurvivorCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RightwardTriggerSurvivorCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RightwardTriggerSurvivors {
  int ways;
  std::vector<int> end;
};
inline RightwardTriggerSurvivors rightward_trigger_survivors(std::vector<std::pair<int, int>> a,
                                                             int mod = 998244353) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  std::sort(a.begin(), a.end());
  int n = (int)a.size();
  std::vector<int> end(n), st, dp(n + 1);
  dp[n] = 1 % mod;
  for (int i = n - 1; i >= 0; --i) {
    auto [x, d] = a[i];
    if (d < 0 || (i + 1 < n && x == a[i + 1].first)) {
      throw std::invalid_argument("invalid devices");
    }
    std::int64_t ceiling = (std::int64_t)x + d;
    int r = i + 1;
    while (!st.empty() && a[st.back()].first < ceiling) {
      r = end[st.back()];
      st.pop_back();
    }
    end[i] = r;
    st.push_back(i);
    dp[i] = int((std::int64_t(dp[i + 1]) + dp[r]) % mod);
  }
  return {dp[0], std::move(end)};
}
} // namespace eez::daily
