#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteFoldZeroPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteFoldZeroPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>> absolute_fold_zero_plan(std::vector<int> a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative entry");
    }
  }
  if (a.empty()) {
    return std::vector<int>{};
  }
  for (int x : a) {
    if ((x & 1) != (a[0] & 1)) {
      return std::nullopt;
    }
  }
  std::vector<int> centers;
  for (;;) {
    auto [l, r] = std::minmax_element(a.begin(), a.end());
    if (!*r) {
      break;
    }
    int x = *l + (*r - *l) / 2;
    centers.push_back(x);
    for (int &v : a) {
      v = v >= x ? v - x : x - v;
    }
  }
  return centers;
}
} // namespace eez::daily
