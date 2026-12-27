// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedLineStoneRemoval.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedLineStoneRemoval.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SharedStoneRemoval {
  std::vector<int> erase, keep;
};
inline SharedStoneRemoval shared_line_stone_removal(const std::vector<Cell> &a) {
  if (a.size() > static_cast<unsigned>(INT32_MAX)) {
    throw std::length_error("stone count");
  }
  int n = a.size();
  std::map<int, int> row, col;
  std::vector<std::vector<int>> adj(n);
  auto link = [&](auto &mp, int key, int i) {
    auto [it, ok] = mp.emplace(key, i);
    if (!ok) {
      adj[i].push_back(it->second);
      adj[it->second].push_back(i);
    }
  };
  for (int i = 0; i < n; ++i) {
    link(row, a[i].r, i);
    link(col, a[i].c, i);
  }
  SharedStoneRemoval v;
  std::vector<bool> seen(n);
  for (int i = 0; i < n; ++i) {
    if (!seen[i]) {
      v.keep.push_back(i);
      std::vector<int> q{i};
      seen[i] = true;
      for (std::size_t t = 0; t < q.size(); ++t) {
        for (int x : adj[q[t]]) {
          if (!seen[x]) {
            seen[x] = true;
            q.push_back(x);
          }
        }
      }
      for (int t = int(q.size()) - 1; t > 0; --t) {
        v.erase.push_back(q[t]);
      }
    }
  }
  return v;
}
} // namespace eez::daily::board
