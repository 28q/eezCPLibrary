#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSolidWeightedWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneSolidWeightedWindow.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SolidWeightPlan {
  std::int64_t score;
  int left;
  bool black;
};
inline SolidWeightPlan one_solid_weighted_window(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0 || static_cast<std::size_t>(k) > a.size()) {
    throw std::invalid_argument("invalid width");
  }
  std::int64_t free = 0, sum = 0, pos = 0;
  for (int x : a) {
    free += std::max(x, 0);
  }
  SolidWeightPlan best{std::numeric_limits<std::int64_t>::min(), 0, false};
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    sum += a[i];
    pos += std::max(a[i], 0);
    if (i >= k) {
      sum -= a[i - k];
      pos -= std::max(a[i - k], 0);
    }
    if (i + 1 >= k) {
      auto v = free - pos + std::max<std::int64_t>(0, sum);
      if (v > best.score) {
        best = {v, i + 1 - k, sum > 0};
      }
    }
  }
  return best;
}
} // namespace eez::daily
