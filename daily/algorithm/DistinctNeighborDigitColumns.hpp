// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctNeighborDigitColumns.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctNeighborDigitColumns.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct DigitColumnPlan {
  int changes;
  std::vector<int> digits;
};
inline DigitColumnPlan distinct_neighbor_digit_columns(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (!w) {
    return {0, {}};
  }
  std::vector<std::array<int, 10>> parent(w);
  std::array<int, 10> dp{}, next{};
  for (int c = 0; c < w; ++c) {
    std::array<int, 10> freq{};
    for (int r = 0; r < h; ++r) {
      int x = a[r][c];
      if (x < 0 || x > 9) {
        throw std::invalid_argument("digit");
      }
      ++freq[x];
    }
    for (int d = 0; d < 10; ++d) {
      int best = d == 0 ? 1 : 0;
      for (int j = 0; j < 10; ++j) {
        if (j != d && dp[j] < dp[best]) {
          best = j;
        }
      }
      parent[c][d] = best;
      next[d] = dp[best] + (h - freq[d]);
    }
    dp = next;
  }
  int d = static_cast<int>(std::min_element(dp.begin(), dp.end()) - dp.begin());
  DigitColumnPlan out{dp[d], std::vector<int>(w)};
  for (int c = w - 1; c >= 0; --c) {
    out.digits[c] = d;
    d = parent[c][d];
  }
  return out;
}
} // namespace eez::daily::board
