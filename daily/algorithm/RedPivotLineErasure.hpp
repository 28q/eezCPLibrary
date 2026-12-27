// https://28q.github.io/eezCPLibrary/daily/algorithm/RedPivotLineErasure.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedPivotLineErasure.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PivotLineMove {
  bool row;
  Cell at;
};
struct RedPivotErasure {
  std::int64_t white;
  std::vector<PivotLineMove> moves;
};
inline RedPivotErasure red_pivot_line_erasure(const Bits &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    return {0, {}};
  }
  if (std::int64_t(h) + w > std::numeric_limits<int>::max()) {
    throw std::length_error("axis count");
  }
  int n = h + w;
  std::vector<std::vector<int>> g(n);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == 'R') {
        g[r].push_back(h + c);
        g[h + c].push_back(r);
      } else if (a[r][c] != 'B') {
        throw std::invalid_argument("color");
      }
    }
  }
  std::vector<char> used(n);
  int isoR = 0, isoC = 0;
  std::vector<std::pair<int, int>> roots;
  for (int s = 0; s < n; ++s) {
    if (g[s].empty()) {
      if (s < h) {
        ++isoR;
      } else {
        ++isoC;
      }
      continue;
    }
    if (used[s]) {
      continue;
    }
    std::vector<int> q{s};
    used[s] = 1;
    for (std::size_t k = 0; k < q.size(); ++k) {
      for (int j : g[q[k]]) {
        if (!used[j]) {
          q.push_back(j);
          used[j] = 1;
        }
      }
    }
    roots.push_back({s, g[s][0]});
  }
  std::int64_t k = roots.size(), rowKeep = (isoR + k) * isoC, colKeep = (isoC + k) * isoR;
  bool keepRow = rowKeep <= colKeep;
  RedPivotErasure ans{std::int64_t(h) * w - std::min(rowKeep, colKeep), {}};
  std::vector<int> par(n, -1);
  for (auto [r, c] : roots) {
    int root = keepRow ? r : c;
    std::vector<int> q{root};
    par[root] = root;
    for (std::size_t i = 0; i < q.size(); ++i) {
      for (int j : g[q[i]]) {
        if (par[j] < 0) {
          par[j] = q[i];
          q.push_back(j);
        }
      }
    }
    for (int i = int(q.size()) - 1; i > 0; --i) {
      int u = q[i], v = par[u];
      ans.moves.push_back({u < h, Cell{std::min(u, v), std::max(u, v) - h}});
    }
  }
  return ans;
}
} // namespace eez::daily::board
