// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequispacedThreeColorTriplets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnequispacedThreeColorTriplets.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> unequispaced_three_color_triplets(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::array<std::int64_t, 3> left{}, right{};
  for (int x : a) {
    if (x < 0 || x > 2) {
      throw std::invalid_argument("color outside 0..2");
    }
    ++right[x];
  }
  const int n = int(a.size());
  std::vector<std::int64_t> out(n);
  for (int j = 0; j < n; ++j) {
    int c = a[j], x = (c + 1) % 3, y = (c + 2) % 3;
    --right[c];
    out[j] = left[x] * right[y] + left[y] * right[x];
    for (int d = 1; d <= j && j + d < n; ++d) {
      if (a[j - d] != c && a[j + d] != c && a[j - d] != a[j + d]) {
        --out[j];
      }
    }
    ++left[c];
  }
  return out;
}
} // namespace eez::daily
