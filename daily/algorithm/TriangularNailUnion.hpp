// https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularNailUnion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularNailUnion.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::int64_t triangular_nail_union(int n, const std::vector<std::array<int, 3>> &ts) {
  if (n < 0 || n > 50000) {
    throw std::invalid_argument("rows");
  }
  std::vector<std::vector<std::pair<int, int>>> starts(n);
  for (auto [r, c, k] : ts) {
    if (r < 0 || r >= n || c < 0 || c > r || k < 0 || k >= n - r) {
      throw std::invalid_argument("triangle");
    }
    starts[r].push_back({c, k});
  }
  std::vector<int> rem(n, -1);
  std::int64_t ans = 0;
  for (int r = 0; r < n; ++r) {
    for (int c = r; c >= 0; --c) {
      rem[c] = std::max({-1, rem[c] - 1, c ? rem[c - 1] - 1 : -1});
    }
    for (auto [c, k] : starts[r]) {
      rem[c] = std::max(rem[c], k);
    }
    for (int c = 0; c <= r; ++c) {
      ans += rem[c] >= 0;
    }
  }
  return ans;
}
} // namespace eez::daily::board
