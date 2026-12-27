// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentPackWaitingTimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentPackWaitingTimes.hpp.html
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<long double> independent_pack_waiting_times(const std::vector<int> &percent,
                                                               int target) {
  if (target < 0) {
    throw std::invalid_argument("negative target");
  }
  if (std::max<std::size_t>(percent.size(), std::size_t(target)) >
      std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("dimension too large");
  }
  int m = std::min(target, int(percent.size()));
  std::vector<long double> p(m + 1);
  p[0] = 1;
  for (int x : percent) {
    if (x < 0 || x > 100) {
      throw std::invalid_argument("invalid percentage");
    }
    if (!m) {
      continue;
    }
    long double rate = x / 100.0L;
    for (int j = m; j >= 1; --j) {
      p[j] = (j == m ? p[j] : p[j] * (1 - rate)) + p[j - 1] * rate;
    }
    p[0] *= 1 - rate;
  }
  long double nonzero = 0;
  for (int j = 1; j <= m; ++j) {
    nonzero += p[j];
  }
  std::vector<long double> e(target + 1, 0);
  for (int t = 1; t <= target; ++t) {
    if (nonzero == 0) {
      e[t] = std::numeric_limits<long double>::infinity();
      continue;
    }
    long double s = 1;
    for (int j = 1; j < t && j <= m; ++j) {
      s += p[j] * e[t - j];
    }
    e[t] = s / nonzero;
  }
  return e;
}
} // namespace eez::daily
