#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPilePrefixAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPilePrefixAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t>
ordered_pile_prefix_allocation(const std::vector<std::vector<int>> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative quota");
  }
  if (k > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("quota too large");
  }
  std::size_t have = 0;
  for (auto &row : a) {
    have += std::min<std::size_t>(k - have, row.size());
  }
  if (have < static_cast<std::size_t>(k)) {
    return std::nullopt;
  }
  constexpr auto neg = std::numeric_limits<std::int64_t>::min();
  std::vector<std::int64_t> d(k + 1, neg);
  d[0] = 0;
  for (auto &row : a) {
    auto nx = d;
    std::int64_t prefix = 0;
    int limit = static_cast<int>(std::min<std::size_t>(k, row.size()));
    for (int t = 1; t <= limit; ++t) {
      prefix += row[t - 1];
      for (int j = 0; j + t <= k; ++j) {
        if (d[j] != neg) {
          nx[j + t] = std::max(nx[j + t], d[j] + prefix);
        }
      }
    }
    d.swap(nx);
  }
  return d[k];
}
} // namespace eez::daily
