#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedMultipliersEndPicks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedMultipliersEndPicks.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t timed_multipliers_end_picks(const std::vector<int> &a,
                                                const std::vector<int> &weights) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (weights.size() > a.size()) {
    throw std::invalid_argument("too many moves");
  }
  int m = static_cast<int>(weights.size()), n = static_cast<int>(a.size());
  std::vector<std::int64_t> d(m + 1);
  auto add = [](std::int64_t x, std::int64_t y) {
    if ((y > 0 && x > std::numeric_limits<std::int64_t>::max() - y) ||
        (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y)) {
      throw std::overflow_error("score out of range");
    }
    return x + y;
  };
  for (int i = m - 1; i >= 0; --i) {
    for (int l = 0; l <= i; ++l) {
      int r = n - 1 - i + l;
      auto x = add(d[l + 1], std::int64_t(a[l]) * weights[i]),
           y = add(d[l], std::int64_t(a[r]) * weights[i]);
      d[l] = std::max(x, y);
    }
  }
  return d[0];
}
} // namespace eez::daily
