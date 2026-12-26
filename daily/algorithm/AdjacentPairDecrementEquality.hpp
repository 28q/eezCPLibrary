#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentPairDecrementEquality.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentPairDecrementEquality.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AdjacentDecrementPlan {
  std::int64_t steps;
  int level;
  std::vector<std::int64_t> edges;
};
inline std::optional<AdjacentDecrementPlan>
adjacent_pair_decrement_equality(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative level");
    }
  }
  if (a.empty()) {
    return AdjacentDecrementPlan{0, 0, {}};
  }
  int n = static_cast<int>(a.size());
  std::int64_t upper = a[0], alt = 0;
  for (int i = 0; i < n; ++i) {
    alt = a[i] - alt;
    if (alt < 0) {
      return std::nullopt;
    }
    if (!(i & 1)) {
      upper = std::min(upper, alt);
    }
  }
  if (n % 2 == 0 && alt) {
    return std::nullopt;
  }
  auto level = n % 2 ? alt : upper;
  if (level > upper) {
    return std::nullopt;
  }
  std::vector<std::int64_t> edges;
  std::int64_t used = 0, x = 0;
  for (int i = 0; i + 1 < n; ++i) {
    x = a[i] - level - x;
    edges.push_back(x);
    used += x;
  }
  return AdjacentDecrementPlan{used, static_cast<int>(level), edges};
}
} // namespace eez::daily
