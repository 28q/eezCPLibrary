// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWaterEqualization.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWaterEqualization.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AlternatingWaterPlan {
  std::int64_t days, height;
};
inline AlternatingWaterPlan alternating_water_equalization(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  if (a.empty()) {
    return {0, 0};
  }
  I h = *std::max_element(a.begin(), a.end());
  AlternatingWaterPlan best{std::numeric_limits<I>::max(), h};
  for (I target : {h, h + 1}) {
    I ones = 0, pairs = 0;
    for (I v : a) {
      I d = target - v;
      ones += d % 2;
      pairs += d / 2;
    }
    I lo = -1, hi = 2 * (ones + 2 * pairs);
    while (hi - lo > 1) {
      I t = lo + (hi - lo) / 2, odd = (t + 1) / 2, even = t / 2;
      if (odd >= ones && std::max<I>(0, pairs - even) <= (odd - ones) / 2) {
        hi = t;
      } else {
        lo = t;
      }
    }
    if (hi < best.days) {
      best = {hi, target};
    }
  }
  return best;
}
} // namespace eez::daily
