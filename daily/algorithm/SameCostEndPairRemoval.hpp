#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameCostEndPairRemoval.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SameCostEndPairRemoval.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int same_cost_end_pair_removal(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  if (n < 2) {
    return 0;
  }
  auto sum = [&](int i, int j) { return std::int64_t(a[i]) + a[j]; };
  int best = 0;
  for (auto t : std::array<std::int64_t, 3>{sum(0, 1), sum(0, n - 1), sum(n - 2, n - 1)}) {
    std::vector<int> d(n + 1);
    for (int len = 2 + n % 2; len <= n; len += 2) {
      for (int l = 0; l + len <= n; ++l) {
        int r = l + len - 1, v = 0;
        if (sum(l, l + 1) == t) {
          v = std::max(v, 1 + d[l + 2]);
        }
        if (sum(l, r) == t) {
          v = std::max(v, 1 + d[l + 1]);
        }
        if (sum(r - 1, r) == t) {
          v = std::max(v, 1 + d[l]);
        }
        d[l] = v;
      }
    }
    best = std::max(best, d[0]);
  }
  return best;
}
} // namespace eez::daily
