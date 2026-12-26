#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankWeightedRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankWeightedRetention.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t> rank_weighted_retention(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative quota");
  }
  if (static_cast<std::size_t>(k) > a.size()) {
    return std::nullopt;
  }
  std::vector<std::int64_t> d(k + 1);
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    for (int j = std::min(k, i + 1); j >= 1; --j) {
      auto x = d[j - 1], y = std::int64_t(j) * a[i];
      if ((y > 0 && x > std::numeric_limits<std::int64_t>::max() - y) ||
          (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y)) {
        throw std::overflow_error("score too large");
      }
      auto val = x + y;
      if (j == i + 1 || val > d[j]) {
        d[j] = val;
      }
    }
  }
  return d[k];
}
} // namespace eez::daily
