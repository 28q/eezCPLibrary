// https://28q.github.io/eezCPLibrary/daily/algorithm/VisitedCellSkipWalk.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisitedCellSkipWalk.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <iterator>
namespace eez::daily::board {
inline std::optional<Cell> visited_cell_skip_walk(int h, int w, Cell p, const std::string &s) {
  if (h <= 0 || w <= 0 || p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
    throw std::invalid_argument("start");
  }
  using Runs = std::map<int, int>;
  std::map<int, Runs> row, col;
  auto put = [](Runs &m, int x) {
    int l = x, r = x;
    auto i = m.lower_bound(x);
    if (i != m.end() && i->first == x + 1) {
      r = i->second;
      i = m.erase(i);
    }
    if (i != m.begin()) {
      auto j = std::prev(i);
      if (j->second == x - 1) {
        l = j->first;
        m.erase(j);
      }
    }
    m.emplace(l, r);
  };
  auto mark = [&]() {
    put(row[p.r], p.c);
    put(col[p.c], p.r);
  };
  mark();
  for (char a : s) {
    if (a == 'E' || a == 'W') {
      auto it = std::prev(row[p.r].upper_bound(p.c));
      p.c = a == 'E' ? it->second + 1 : it->first - 1;
    } else if (a == 'N' || a == 'S') {
      auto it = std::prev(col[p.c].upper_bound(p.r));
      p.r = a == 'S' ? it->second + 1 : it->first - 1;
    } else {
      throw std::invalid_argument("compass");
    }
    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w) {
      return {};
    }
    mark();
  }
  return p;
}
} // namespace eez::daily::board
