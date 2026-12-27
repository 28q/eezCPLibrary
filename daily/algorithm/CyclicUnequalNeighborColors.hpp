// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicUnequalNeighborColors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicUnequalNeighborColors.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct UnequalCycleColoring {
  int count;
  std::vector<int> color;
};
inline UnequalCycleColoring cyclic_unequal_neighbor_colors(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  UnequalCycleColoring out{int(n > 0), std::vector<int>(n)};
  int equal = -1;
  bool diff = false;
  for (int i = 0; i < n; ++i) {
    int j = i + 1 == n ? 0 : i + 1;
    if (a[i] == a[j]) {
      equal = i;
    } else {
      diff = true;
    }
  }
  if (!diff) {
    return out;
  }
  out.count = 2;
  int start = (equal + 1) % n;
  for (int k = 0; k < n; ++k) {
    out.color[(k + start) % n] = k % 2;
  }
  if (n % 2 && equal < 0) {
    out.count = 3;
    out.color[n - 1] = 2;
  }
  return out;
}
} // namespace eez::daily
