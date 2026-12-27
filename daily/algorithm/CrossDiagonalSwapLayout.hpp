// https://28q.github.io/eezCPLibrary/daily/algorithm/CrossDiagonalSwapLayout.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossDiagonalSwapLayout.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CrossDiagonalOrder {
  std::vector<int> rows, cols;
};
inline std::optional<CrossDiagonalOrder> cross_diagonal_swap_layout(const Bits &g) {
  auto [n, w] = detail::bits(g);
  if (n != w || !(n % 2)) {
    throw std::invalid_argument("odd square");
  }
  std::vector<std::vector<int>> a(n), b(n);
  for (int r = 0; r < n; ++r) {
    for (int c = 0; c < n; ++c) {
      if (g[r][c] == '1') {
        if (a[r].size() == 2 || b[c].size() == 2) {
          return {};
        }
        a[r].push_back(c);
        b[c].push_back(r);
      }
    }
  }
  CrossDiagonalOrder z{std::vector<int>(n, -1), std::vector<int>(n, -1)};
  int at = 0;
  std::vector<bool> seen(n);
  for (int r = 0; r < n; ++r) {
    if (seen[r]) {
      continue;
    }
    if (a[r].size() == 1) {
      int c = a[r][0];
      if (b[c].size() != 1 || z.rows[n / 2] != -1) {
        return {};
      }
      z.rows[n / 2] = r;
      z.cols[n / 2] = c;
    } else if (a[r].size() == 2) {
      int u = a[r][0], v = a[r][1];
      if (b[u] != b[v] || b[u].size() != 2 || at >= n / 2) {
        return {};
      }
      int s = b[u][0] ^ b[u][1] ^ r;
      seen[s] = true;
      z.rows[at] = r;
      z.rows[n - 1 - at] = s;
      z.cols[at] = u;
      z.cols[n - 1 - at] = v;
      ++at;
    } else {
      return {};
    }
  }
  if (z.rows[n / 2] < 0 || at != n / 2) {
    return {};
  }
  return z;
}
} // namespace eez::daily::board
