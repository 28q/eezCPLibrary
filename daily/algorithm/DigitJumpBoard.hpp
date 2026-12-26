// https://28q.github.io/eezCPLibrary/daily/algorithm/DigitJumpBoard.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitJumpBoard.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<int> digit_jump_board(const Bits &g, Cell start) {
  auto [h, w] = detail::shape(g);
  for (auto const &row : g) {
    for (char x : row) {
      if (x != 'H' && (x < '1' || x > '9')) {
        throw std::invalid_argument("digit/hole");
      }
    }
  }
  if (start.r < 0 || start.r >= h || start.c < 0 || start.c >= w) {
    throw std::invalid_argument("start");
  }
  if (g[start.r][start.c] == 'H') {
    return 0;
  }
  int s = start.r * w + start.c, n = h * w;
  std::vector<bool> seen(n);
  std::vector<int> deg(n), best(n), reach{s};
  seen[s] = true;
  auto each = [&](int v, auto fn) {
    int jump = g[v / w][v % w] - '0';
    for (int d = 0; d < 4; ++d) {
      auto r = std::int64_t(v / w) + jump * detail::dr[d],
           c = std::int64_t(v % w) + jump * detail::dc[d];
      if (r >= 0 && c >= 0 && r < h && c < w && g[r][c] != 'H') {
        fn(static_cast<int>(r * w + c));
      }
    }
  };
  for (std::size_t i = 0; i < reach.size(); ++i) {
    each(reach[i], [&](int u) {
      ++deg[u];
      if (!seen[u]) {
        seen[u] = true;
        reach.push_back(u);
      }
    });
  }
  std::vector<int> order;
  for (int v : reach) {
    if (!deg[v]) {
      order.push_back(v);
    }
  }
  best[s] = 1;
  int ans = 0;
  for (std::size_t i = 0; i < order.size(); ++i) {
    int v = order[i];
    ans = std::max(ans, best[v]);
    each(v, [&](int u) {
      best[u] = std::max(best[u], best[v] + 1);
      if (!--deg[u]) {
        order.push_back(u);
      }
    });
  }
  if (order.size() != reach.size()) {
    return std::nullopt;
  }
  return ans;
}
} // namespace eez::daily::board
