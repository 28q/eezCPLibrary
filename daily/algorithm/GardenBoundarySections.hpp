// https://28q.github.io/eezCPLibrary/daily/algorithm/GardenBoundarySections.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GardenBoundarySections.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct GardenSection {
  Cell first;
  char label;
  int area;
  std::int64_t perimeter, sides;
};
inline std::vector<GardenSection> garden_boundary_sections(const Bits &g) {
  auto [h, w] = detail::shape(g);
  std::vector<char> seen(h * w);
  std::vector<GardenSection> result;
  for (int source = 0; source < h * w; ++source) {
    if (!seen[source]) {
      char mark = g[source / w][source % w];
      GardenSection p{{source / w, source % w}, mark, 0, 0, 0};
      std::queue<int> q;
      q.push(source);
      seen[source] = 1;
      auto same = [&](int r, int c) {
        return r >= 0 && r < h && c >= 0 && c < w && g[r][c] == mark;
      };
      while (!q.empty()) {
        int v = q.front();
        q.pop();
        ++p.area;
        int r = v / w, c = v % w;
        for (int d = 0; d < 4; ++d) {
          int j = (d + 1) % 4, rr = r + detail::dr[d], cc = c + detail::dc[d];
          bool a = same(rr, cc), b = same(r + detail::dr[j], c + detail::dc[j]);
          if (!a) {
            ++p.perimeter;
          } else if (!seen[rr * w + cc]) {
            seen[rr * w + cc] = 1;
            q.push(rr * w + cc);
          }
          p.sides += (!a && !b) || (a && b && !same(rr + detail::dr[j], cc + detail::dc[j]));
        }
      }
      result.push_back(p);
    }
  }
  return result;
}
} // namespace eez::daily::board
