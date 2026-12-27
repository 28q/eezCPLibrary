#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeMonotoneColoring.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeMonotoneColoring.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>> opposite_monotone_coloring(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  if (a.empty()) {
    return std::vector<int>{};
  }
  int n = (int)a.size();
  std::optional<L> right = std::numeric_limits<L>::max(), left = std::numeric_limits<L>::min();
  std::vector<std::array<int, 2>> par(n);
  for (int i = 1; i < n; ++i) {
    std::optional<L> nr, nl;
    if (right && a[i - 1] < a[i]) {
      nr = *right;
      par[i][0] = 0;
    }
    if (left && *left < a[i] && (!nr || a[i - 1] > *nr)) {
      nr = a[i - 1];
      par[i][0] = 1;
    }
    if (left && a[i - 1] > a[i]) {
      nl = *left;
      par[i][1] = 1;
    }
    if (right && *right > a[i] && (!nl || a[i - 1] < *nl)) {
      nl = a[i - 1];
      par[i][1] = 0;
    }
    right = nr;
    left = nl;
  }
  if (!right && !left) {
    return std::nullopt;
  }
  int state = right ? 0 : 1;
  std::vector<int> colors(n);
  for (int i = n; i-- > 0;) {
    colors[i] = state;
    if (i) {
      state = par[i][state];
    }
  }
  return colors;
}
} // namespace eez::daily
