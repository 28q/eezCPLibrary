#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianOverwriteConsensus.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MedianOverwriteConsensus.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline bool median_overwrite_consensus(const std::vector<int> &a, int target) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return true;
  }
  if (std::find(a.begin(), a.end(), target) == a.end()) {
    return false;
  }
  if (a.size() == 1) {
    return true;
  }
  int last = -3;
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    if (a[i] >= target) {
      if (i - last <= 2) {
        return true;
      }
      last = i;
    }
  }
  return false;
}
} // namespace eez::daily
