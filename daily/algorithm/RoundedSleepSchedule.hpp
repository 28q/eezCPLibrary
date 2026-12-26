#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSleepSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSleepSchedule.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int rounded_sleep_schedule(const std::vector<int> &durations, int cycle, int low, int high) {
  if (cycle <= 0 || low < 0 || high < low || high >= cycle) {
    throw std::invalid_argument("invalid good time window");
  }
  if (durations.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many days");
  }
  std::vector<int> cur(cycle, -1), next(cycle, -1);
  cur[0] = 0;
  for (int len : durations) {
    if (len < 1) {
      throw std::invalid_argument("sleep lengths must be positive");
    }
    std::fill(next.begin(), next.end(), -1);
    for (int h = 0; h < cycle; ++h) {
      if (cur[h] >= 0) {
        for (int skip = 0; skip <= 1; ++skip) {
          const int t = static_cast<int>((static_cast<long long>(h) + len - skip) % cycle);
          next[t] = std::max(next[t], cur[h] + int(low <= t && t <= high));
        }
      }
    }
    next.swap(cur);
  }
  return *std::max_element(cur.begin(), cur.end());
}
} // namespace eez::daily
