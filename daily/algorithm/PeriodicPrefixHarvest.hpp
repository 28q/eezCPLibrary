#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPrefixHarvest.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPrefixHarvest.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PrefixHarvestPlan {
  std::int64_t score, first_day;
};
inline PrefixHarvestPlan periodic_prefix_harvest(const std::vector<int> &a,
                                                 const std::vector<int> &widths,
                                                 std::int64_t days) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty() || widths.empty() || days < 0) {
    throw std::invalid_argument("empty input or negative days");
  }
  int n = (int)a.size();
  for (int w : widths) {
    if (w <= 0 || w > n) {
      throw std::invalid_argument("invalid width");
    }
  }
  std::vector<std::int64_t> v(a.begin(), a.end());
  PrefixHarvestPlan best{0, 0};
  for (std::int64_t d = 1; d <= std::min(days, 2 * std::int64_t(n) + 1); ++d) {
    int fixed = 0;
    for (int i = 0; i < n; ++i) {
      fixed += v[i] == i + 1;
    }
    auto val = fixed + (days - d) / 2;
    if (!best.first_day || val > best.score) {
      best = {val, d};
    }
    int w = widths[static_cast<std::size_t>(d - 1) % widths.size()];
    for (int i = 0; i < w; ++i) {
      ++v[i];
    }
  }
  return best;
}
} // namespace eez::daily
