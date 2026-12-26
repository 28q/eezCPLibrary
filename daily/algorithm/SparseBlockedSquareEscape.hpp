// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseBlockedSquareEscape.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseBlockedSquareEscape.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline bool sparse_blocked_square_escape(int side, const std::vector<Cell> &blocked, Cell start,
                                         Cell goal) {
  if (side <= 0) {
    throw std::invalid_argument("side");
  }
  std::vector<int> ys{0, side - 1}, xs = ys;
  auto add = [&](Cell p) {
    if (p.r < 0 || p.r >= side || p.c < 0 || p.c >= side) {
      throw std::invalid_argument("cell");
    }
    for (int d = -1; d <= 1; ++d) {
      if (p.r + d >= 0 && p.r + d < side) {
        ys.push_back(p.r + d);
      }
      if (p.c + d >= 0 && p.c + d < side) {
        xs.push_back(p.c + d);
      }
    }
  };
  add(start);
  add(goal);
  for (Cell p : blocked) {
    add(p);
  }
  auto compress = [](auto &v) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
  };
  compress(ys);
  compress(xs);
  if (ys.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - 1) / xs.size()) {
    throw std::length_error("compressed board");
  }
  int h = static_cast<int>(ys.size()), w = static_cast<int>(xs.size());
  auto id = [&](Cell p) {
    int i = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), p.r) - ys.begin()),
        j = static_cast<int>(std::lower_bound(xs.begin(), xs.end(), p.c) - xs.begin());
    return i * w + j;
  };
  std::vector<char> seen(h * w);
  for (Cell p : blocked) {
    seen[id(p)] = 1;
  }
  int s = id(start), t = id(goal);
  if (seen[s] || seen[t]) {
    return false;
  }
  std::queue<int> q;
  q.push(s);
  seen[s] = 1;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    if (u == t) {
      return true;
    }
    for (int d = 0; d < 4; ++d) {
      int i = u / w + detail::dr[d], j = u % w + detail::dc[d];
      if (i < 0 || i >= h || j < 0 || j >= w) {
        continue;
      }
      int v = i * w + j;
      if (!seen[v]) {
        seen[v] = 1;
        q.push(v);
      }
    }
  }
  return false;
}
} // namespace eez::daily::board
