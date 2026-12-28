// https://28q.github.io/eezCPLibrary/daily/algorithm/EdgeWarningExplorers.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EdgeWarningExplorers.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_set>
namespace eez::daily::board {
struct EdgeExplorer {
  Cell position;
  int dir;
  std::string program;
};
struct EdgeExplorerEnd {
  Cell position;
  int dir;
  bool lost;
};
inline std::vector<EdgeExplorerEnd>
edge_warning_explorers(int h, int w, const std::vector<EdgeExplorer> &robots) {
  if (h < 1 || w < 1) {
    throw std::invalid_argument("shape");
  }
  std::unordered_set<std::int64_t> warn;
  std::vector<EdgeExplorerEnd> out;
  for (auto &z : robots) {
    Cell p = z.position;
    int d = z.dir;
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || d < 0 || d > 3) {
      throw std::invalid_argument("start");
    }
    bool lost = false;
    for (char c : z.program) {
      if (c != 'L' && c != 'R' && c != 'F') {
        throw std::invalid_argument("instruction");
      }
      if (lost) {
        continue;
      }
      if (c == 'L') {
        d = (d + 3) % 4;
      } else if (c == 'R') {
        d = (d + 1) % 4;
      } else {
        Cell q{p.r + detail::dr[d], p.c + detail::dc[d]};
        if (q.r >= 0 && q.r < h && q.c >= 0 && q.c < w) {
          p = q;
        } else if (warn.insert(std::int64_t(p.r) * w + p.c).second) {
          lost = true;
        }
      }
    }
    out.push_back({p, d, lost});
  }
  return out;
}
} // namespace eez::daily::board
