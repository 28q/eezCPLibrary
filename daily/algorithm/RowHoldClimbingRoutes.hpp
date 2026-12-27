// https://28q.github.io/eezCPLibrary/daily/algorithm/RowHoldClimbingRoutes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowHoldClimbingRoutes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint32_t row_hold_climbing_routes(const std::vector<std::string> &a, int d,
                                              std::uint32_t mod = 1000000007) {
  auto [h, w] = detail::shape(a);
  if (d <= 0 || !mod) {
    throw std::invalid_argument("climb parameters");
  }
  for (const auto &row : a) {
    for (char ch : row) {
      if (ch != '.' && ch != '#') {
        throw std::invalid_argument("hold");
      }
    }
  }
  if (!h || !w) {
    return 0;
  }
  std::vector<std::uint32_t> x(w), y(w), p(w + 1);
  for (int c = 0; c < w; ++c) {
    x[c] = a.back()[c] == '.' ? 1U % mod : 0;
  }
  auto sum = [&](int row, int dist) {
    for (int c = 0; c < w; ++c) {
      p[c + 1] = (std::uint64_t(p[c]) + x[c]) % mod;
    }
    for (int c = 0; c < w; ++c) {
      int l = std::max(0, c - dist), r = int(std::min<std::int64_t>(w, std::int64_t(c) + dist + 1));
      y[c] = a[row][c] == '.' ? (std::uint64_t(p[r]) + mod - p[l]) % mod : 0;
    }
    x.swap(y);
  };
  for (int r = h - 1; r >= 0; --r) {
    sum(r, d);
    if (r) {
      sum(r - 1, d - 1);
    }
  }
  std::uint64_t res = 0;
  for (auto v : x) {
    res = (res + v) % mod;
  }
  return res;
}
} // namespace eez::daily::board
