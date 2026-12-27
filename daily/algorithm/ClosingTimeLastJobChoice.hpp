// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosingTimeLastJobChoice.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ClosingTimeLastJobChoice.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::int64_t closing_time_last_job_value(const std::vector<std::pair<int, int>> &a, int T) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (T < 0) {
    throw std::invalid_argument("negative deadline");
  }
  using I = std::int64_t;
  I sum = 0;
  for (auto [d, v] : a) {
    (void)v;
    if (d < 0) {
      throw std::invalid_argument("negative duration");
    }
    sum += d;
  }
  if (!T) {
    return 0;
  }
  int bound = int(std::min<I>(T - 1, sum));
  std::vector<I> timed(bound + 1, -1), late(timed);
  timed[0] = 0;
  I ans = 0;
  for (auto [d, v] : a) {
    if (v <= 0) {
      continue;
    }
    for (int t = bound; t >= 0; --t) {
      I old = timed[t], z = late[t];
      if (d <= bound - t) {
        if (z >= 0) {
          late[t + d] = std::max(late[t + d], z + v);
        }
        if (old >= 0) {
          timed[t + d] = std::max(timed[t + d], old + v);
        }
      }
      if (old >= 0) {
        late[t] = std::max(late[t], old + v);
      }
    }
  }
  for (I z : late) {
    ans = std::max(ans, z);
  }
  return ans;
}
} // namespace eez::daily
