// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedExtremaWindowStarts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedExtremaWindowStarts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<int, int>> fixed_extrema_window_starts(const std::vector<int> &a,
                                                                    int lo, int hi) {
  if (lo > hi) {
    throw std::invalid_argument("reversed bounds");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int after_bad = 0, last_lo = -1, last_hi = -1;
  std::vector<std::pair<int, int>> out;
  for (int r = 0; r < int(a.size()); ++r) {
    if (a[r] < lo || a[r] > hi) {
      after_bad = r + 1;
    }
    if (a[r] == lo) {
      last_lo = r;
    }
    if (a[r] == hi) {
      last_hi = r;
    }
    out.emplace_back(after_bad, std::max(after_bad, std::min(last_lo, last_hi) + 1));
  }
  return out;
}
} // namespace eez::daily
