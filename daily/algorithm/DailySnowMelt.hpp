#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySnowMelt.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DailySnowMelt.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// At start of day i, a new pile appears; then every live pile independently loses up to heat[i].
inline std::vector<std::int64_t> daily_snow_melt(const std::vector<int> &piles,
                                                 const std::vector<int> &heat) {
  if (piles.size() != heat.size()) {
    throw std::invalid_argument("mismatched days");
  }
  if (piles.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many days");
  }
  const int n = static_cast<int>(piles.size());
  std::vector<std::int64_t> prefix(n + 1), extra(n), out(n);
  std::vector<int> delta(n + 1);
  for (int i = 0; i < n; ++i) {
    if (heat[i] < 0 || piles[i] < 0) {
      throw std::invalid_argument("negative snow or heat");
    }
    prefix[i + 1] = prefix[i] + heat[i];
  }
  for (int i = 0; i < n; ++i) {
    const auto limit = prefix[i] + piles[i];
    const auto it = std::upper_bound(prefix.begin() + i, prefix.end(), limit);
    const int j = static_cast<int>(it - prefix.begin()) - 1; // full melt on [i,j)
    ++delta[i];
    --delta[j];
    if (j < n) {
      extra[j] += limit - prefix[j];
    }
  }
  int active = 0;
  for (int i = 0; i < n; ++i) {
    active += delta[i];
    out[i] = std::int64_t(active) * heat[i] + extra[i];
  }
  return out;
}
} // namespace eez::daily
