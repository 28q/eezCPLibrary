#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualOrRunTiling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualOrRunTiling.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>> equal_or_run_tiling(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  std::vector<int> prev(n + 1, -1);
  prev[0] = 0;
  for (int k = 2; k <= n; ++k) {
    if (prev[k - 2] != -1 && a[k - 2] == a[k - 1]) {
      prev[k] = k - 2;
    }
    if (k < 3 || prev[k - 3] == -1) {
      continue;
    }
    auto x = std::int64_t(a[k - 3]), y = std::int64_t(a[k - 2]), z = std::int64_t(a[k - 1]);
    if ((x == y && y == z) || (x + 1 == y && y + 1 == z)) {
      prev[k] = k - 3;
    }
  }
  if (prev[n] == -1) {
    return std::nullopt;
  }
  std::vector<int> out;
  for (int i = n; i; i = prev[i]) {
    out.push_back(i);
  }
  std::reverse(out.begin(), out.end());
  return out;
}
} // namespace eez::daily
