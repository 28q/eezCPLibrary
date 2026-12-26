#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardedRunResetSequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RewardedRunResetSequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t rewarded_run_reset_sequence(const std::vector<int> &a,
                                                const std::vector<int> &bonus) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  std::vector<std::int64_t> d(n + 1);
  for (int i = 0; i < n; ++i) {
    auto reset = *std::max_element(d.begin(), d.begin() + i + 1);
    for (int j = i + 1; j >= 1; --j) {
      d[j] = d[j - 1] + a[i] + (static_cast<std::size_t>(j) <= bonus.size() ? bonus[j - 1] : 0);
    }
    d[0] = reset;
  }
  return *std::max_element(d.begin(), d.end());
}
} // namespace eez::daily
