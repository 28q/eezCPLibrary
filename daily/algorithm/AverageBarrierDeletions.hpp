#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageBarrierDeletions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AverageBarrierDeletions.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Delete positions as BARRIERS: segments across a deleted element are not joined.
inline std::vector<int> average_barrier_deletions(const std::vector<int> &a, int threshold) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many items");
  }
  int last = -1;
  std::vector<int> out;
  for (int r = 1; r < static_cast<int>(a.size()); ++r) {
    const auto two = std::int64_t(a[r - 1]) + a[r];
    const bool bad2 = r - 1 > last && two < 2LL * threshold;
    const bool bad3 = r - 2 > last && two + a[r - 2] < 3LL * threshold;
    if (bad2 || bad3) {
      out.push_back(r);
      last = r;
    }
  }
  return out;
}
} // namespace eez::daily
