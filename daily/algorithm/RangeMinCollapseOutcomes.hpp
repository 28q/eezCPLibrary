// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeMinCollapseOutcomes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinCollapseOutcomes.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int range_min_collapse_outcomes(const std::vector<int> &a, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("invalid modulus");
  }
  if (std::set<int>(a.begin(), a.end()).size() != a.size()) {
    throw std::invalid_argument("distinct values required");
  }
  if (a.empty()) {
    return 1 % mod;
  }
  using I = std::int64_t;
  const int n = (int)a.size();
  std::vector<int> st, dp(n), pref(n + 1);
  I active = 0;
  for (int j = 0; j < n; ++j) {
    while (!st.empty() && a[st.back()] > a[j]) {
      active = (active - dp[st.back()] + mod) % mod;
      st.pop_back();
    }
    int p = st.empty() ? -1 : st.back();
    I options = active + (p < 0) + (static_cast<I>(pref[j]) - pref[p + 1]);
    dp[j] = (int)((options + mod) % mod);
    pref[j + 1] = (int)((static_cast<I>(pref[j]) + dp[j]) % mod);
    active = (active + dp[j]) % mod;
    st.push_back(j);
  }
  return (int)active;
}
} // namespace eez::daily
