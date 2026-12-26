#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicHolidayProductivity.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicHolidayProductivity.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CyclicHolidayPlan {
  std::int64_t production;
  std::vector<int> holidays;
};
inline CyclicHolidayPlan cyclic_holiday_productivity(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    throw std::invalid_argument("empty week");
  }
  int n = (int)a.size();
  std::vector<std::int64_t> gain(n + 1), dp(n + 1);
  std::vector<int> from(n + 1);
  for (int g = 2; g <= n; ++g) {
    gain[g] = gain[g - 1] + a[g / 2 - 1];
  }
  for (int i = 1; i <= n; ++i) {
    dp[i] = dp[i - 1];
    from[i] = i - 1;
    for (int g = 2; g <= i; ++g) {
      if (dp[i - g] + gain[g] > dp[i]) {
        dp[i] = dp[i - g] + gain[g];
        from[i] = i - g;
      }
    }
  }
  std::vector<int> h;
  for (int i = n; i;) {
    i = from[i];
    h.push_back(i);
  }
  std::reverse(h.begin(), h.end());
  return {dp[n], h};
}
} // namespace eez::daily
