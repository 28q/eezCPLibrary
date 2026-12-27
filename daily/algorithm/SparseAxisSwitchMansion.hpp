// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseAxisSwitchMansion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseAxisSwitchMansion.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
inline std::int64_t sparse_axis_switch_mansion(int h, int w, const std::vector<Cell> &sw) {
  if (h < 1 || w < 1 || sw.size() > 1000000) {
    throw std::invalid_argument("dimensions");
  }
  using P = std::pair<int, int>;
  using I = std::int64_t;
  std::map<P, bool> m{{{0, 0}, false}, {{h - 1, w - 1}, false}};
  for (auto [r, c] : sw) {
    if (r < 0 || r >= h || c < 0 || c >= w) {
      throw std::invalid_argument("switch");
    }
    m[{r, c}] = true;
  }
  int n = m.size();
  std::vector<std::vector<P>> g(2 * n);
  auto join = [&](int a, int b, int d) {
    g[a].push_back({b, d});
    g[b].push_back({a, d});
  };
  std::map<int, P> prev;
  int row = -1, col = -1, i = 0;
  for (auto [p, toggle] : m) {
    auto [r, c] = p;
    if (row == r) {
      join(2 * (i - 1) + 1, 2 * i + 1, c - col);
    }
    if (auto j = prev.find(c); j != prev.end()) {
      join(2 * j->second.first, 2 * i, r - j->second.second);
    }
    if (toggle) {
      join(2 * i, 2 * i + 1, 1);
    }
    prev[c] = {i, r};
    row = r;
    col = c;
    ++i;
  }
  using Q = std::pair<I, int>;
  std::priority_queue<Q, std::vector<Q>, std::greater<Q>> q;
  std::vector<I> d(2 * n, std::numeric_limits<I>::max());
  d[0] = 0;
  q.push({0, 0});
  while (!q.empty()) {
    auto [v, j] = q.top();
    q.pop();
    if (v != d[j]) {
      continue;
    }
    if (j / 2 == n - 1) {
      return v;
    }
    for (auto [u, c] : g[j]) {
      if (v + c < d[u]) {
        d[u] = v + c;
        q.push({d[u], u});
      }
    }
  }
  return -1;
}
} // namespace eez::daily::board
