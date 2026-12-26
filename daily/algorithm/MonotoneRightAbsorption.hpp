#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneRightAbsorption.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneRightAbsorption.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RightAbsorptionPeak {
  std::int64_t value;
  int left, right;
};
// Merge x,y -> x+y only if x <= y. Return a maximum survivor and the interval it absorbed.
inline RightAbsorptionPeak monotone_right_absorption(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many cells");
  }
  RightAbsorptionPeak best{0, 0, 0};
  std::int64_t s = 0;
  int r = static_cast<int>(a.size());
  for (int i = r - 1; i >= 0; --i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative mass");
    }
    if (a[i] > s) {
      r = i + 1;
      s = 0;
    }
    s += a[i];
    if (s > best.value || best.left == best.right) {
      best = {s, i, r};
    }
  }
  return best;
}
} // namespace eez::daily
