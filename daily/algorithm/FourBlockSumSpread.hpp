// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourBlockSumSpread.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FourBlockSumSpread.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FourBlockSpread {
  std::int64_t spread;
  std::array<int, 3> cuts;
};
inline std::optional<FourBlockSpread> four_block_sum_spread(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  std::vector<I> p(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] <= 0) {
      throw std::invalid_argument("positive elements required");
    }
    p[i + 1] = p[i] + a[i];
  }
  if (n < 4) {
    return std::nullopt;
  }
  FourBlockSpread best{std::numeric_limits<I>::max(), {1, 2, 3}};
  for (int m = 2; m <= n - 2; ++m) {
    int i0 = int(std::lower_bound(p.begin() + 1, p.begin() + m, (p[m] + 1) / 2) - p.begin());
    int j0 =
        int(std::lower_bound(p.begin() + m + 1, p.begin() + n, (p[m] + p[n] + 1) / 2) - p.begin());
    for (int i : {i0 - 1, i0}) {
      for (int j : {j0 - 1, j0}) {
        if (0 < i && i < m && m < j && j < n) {
          std::array<I, 4> s{p[i], p[m] - p[i], p[j] - p[m], p[n] - p[j]};
          auto [lo, hi] = std::minmax_element(s.begin(), s.end());
          if (*hi - *lo < best.spread) {
            best = {*hi - *lo, {i, m, j}};
          }
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily
