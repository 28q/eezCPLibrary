#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlySortedMultiples.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlySortedMultiples.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SortedMultiplePlan {
  std::int64_t steps;
  std::vector<std::int64_t> multiplier;
};
inline SortedMultiplePlan strictly_sorted_multiples(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("nonpositive step");
    }
  }
  int n = static_cast<int>(a.size());
  if (!n) {
    return {0, {}};
  }
  auto lim = std::numeric_limits<std::int64_t>::max();
  SortedMultiplePlan best{lim, {}};
  bool found = false;
  for (int p = 0; p < n; ++p) {
    std::vector<std::int64_t> m(n);
    std::int64_t s = 0;
    bool ok = true;
    for (int direction : {-1, 1}) {
      std::int64_t prev = 0;
      for (int j = p + direction; j >= 0 && j < n; j += direction) {
        auto t = prev / a[j] + 1;
        if (t > lim - s || (found && s + t >= best.steps)) {
          ok = false;
          break;
        }
        s += t;
        m[j] = t * direction;
        prev = t * a[j];
      }
      if (!ok) {
        break;
      }
    }
    if (ok && (!found || s < best.steps)) {
      found = true;
      best = {s, std::move(m)};
    }
  }
  if (!found) {
    throw std::overflow_error("minimum cost exceeds int64");
  }
  return best;
}
} // namespace eez::daily
