// https://28q.github.io/eezCPLibrary/daily/algorithm/SmokeBlockedDeliveryTours.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmokeBlockedDeliveryTours.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
inline std::uint64_t smoke_blocked_delivery_tours(const Bits &a, std::size_t max_states = 3000000) {
  auto [h, w] = detail::shape(a);
  std::vector<Cell> p;
  Cell home{-1, -1};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char x = a[r][c];
      if (x == 'H') {
        p.push_back({r, c});
      } else if (x == 'C' && home.r < 0) {
        home = {r, c};
      } else if (x != '.') {
        throw std::invalid_argument("house or church");
      }
    }
  }
  if (home.r < 0 || p.size() > 23) {
    throw std::invalid_argument("church or house count");
  }
  int n = p.size();
  p.push_back(home);
  using U = std::uint64_t;
  unsigned all = (1U << n) - 1;
  std::vector<std::vector<unsigned>> mid(n + 1, std::vector<unsigned>(n + 1, ~0U));
  for (int i = 0; i <= n; ++i) {
    for (int j = 0; j <= n; ++j) {
      auto [r, c] = p[i];
      auto [y, x] = p[j];
      if (r != y && c != x) {
        continue;
      }
      unsigned m = 0;
      for (int k = 0; k < n; ++k) {
        auto [v, u] = p[k];
        if ((r == y && v == r && std::min(c, x) < u && u < std::max(c, x)) ||
            (c == x && u == c && std::min(r, y) < v && v < std::max(r, y))) {
          m |= 1U << k;
        }
      }
      mid[i][j] = m;
    }
  }
  std::unordered_map<U, U> memo;
  auto solve = [&](auto &&self, int i, unsigned m) -> U {
    if (m == all) {
      return mid[i][n] != ~0U && !(m & mid[i][n]);
    }
    U key = (U(m) << 5) | unsigned(i);
    auto it = memo.find(key);
    if (it != memo.end()) {
      return it->second;
    }
    if (memo.size() >= max_states) {
      throw std::length_error("memo budget");
    }
    memo.emplace(key, 0);
    U v = 0;
    for (int j = 0; j < n; ++j) {
      if (!(m >> j & 1) && mid[i][j] != ~0U && !(m & mid[i][j])) {
        U d = self(self, j, m | 1U << j);
        if (std::numeric_limits<U>::max() - v < d) {
          throw std::overflow_error("tour count");
        }
        v += d;
      }
    }
    memo[key] = v;
    return v;
  };
  return solve(solve, n, 0);
}
} // namespace eez::daily::board
