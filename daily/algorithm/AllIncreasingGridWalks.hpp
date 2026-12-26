// https://28q.github.io/eezCPLibrary/daily/algorithm/AllIncreasingGridWalks.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllIncreasingGridWalks.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
struct IncreasingWalkCounts {
  std::uint32_t total;
  std::vector<std::vector<std::uint32_t>> ending;
};
inline IncreasingWalkCounts all_increasing_grid_walks(const Matrix &a, std::uint32_t mod) {
  auto [h, w] = detail::shape(a);
  if (!mod) {
    throw std::invalid_argument("zero modulus");
  }
  int n = h * w;
  std::vector<int> order(n);
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(),
            [&](int x, int y) { return a[x / w][x % w] < a[y / w][y % w]; });
  IncreasingWalkCounts z{0,
                         std::vector<std::vector<std::uint32_t>>(h, std::vector<std::uint32_t>(w))};
  for (int v : order) {
    int r = v / w, c = v % w;
    std::uint64_t val = 1;
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y >= 0 && y < h && x >= 0 && x < w && a[y][x] < a[r][c]) {
        val += z.ending[y][x];
      }
    }
    z.ending[r][c] = static_cast<std::uint32_t>(val % mod);
    z.total = static_cast<std::uint32_t>((std::uint64_t(z.total) + z.ending[r][c]) % mod);
  }
  return z;
}
} // namespace eez::daily::board
