#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSegmentRestarts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSegmentRestarts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// The first term of each block is positive, and the signs alternate inside it.
inline std::int64_t alternating_segment_restarts(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many cells");
  }
  if (a.empty()) {
    return 0;
  }
  std::int64_t plus = a.front(), best = plus;
  for (std::size_t i = 1; i < a.size(); ++i) {
    const auto next = best + a[i], minus = plus - a[i];
    plus = next;
    best = std::max(next, minus);
  }
  return best;
}
} // namespace eez::daily
