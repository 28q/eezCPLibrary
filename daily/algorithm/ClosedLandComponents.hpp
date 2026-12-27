// https://28q.github.io/eezCPLibrary/daily/algorithm/ClosedLandComponents.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosedLandComponents.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ClosedLandProfile {
  std::vector<int> area;
  int total = 0;
  Matrix label;
};
inline ClosedLandProfile closed_land_components(const Bits &g) {
  auto [h, w] = detail::bits(g);
  ClosedLandProfile z;
  z.label = Matrix(h, std::vector<int>(w, -1));
  std::vector<bool> seen(h * w);
  for (int p = 0; p < h * w; ++p) {
    if (!seen[p] && g[p / w][p % w] == '1') {
      seen[p] = true;
      std::vector<int> q{p};
      bool edge = false;
      for (std::size_t i = 0; i < q.size(); ++i) {
        int v = q[i], r = v / w, c = v % w;
        edge |= !r || !c || r + 1 == h || c + 1 == w;
        for (int d = 0; d < 4; ++d) {
          int a = r + detail::dr[d], b = c + detail::dc[d];
          if (a >= 0 && a < h && b >= 0 && b < w && !seen[a * w + b] && g[a][b] == '1') {
            seen[a * w + b] = true;
            q.push_back(a * w + b);
          }
        }
      }
      if (!edge) {
        int id = z.area.size();
        z.area.push_back(q.size());
        z.total += int(q.size());
        for (int v : q) {
          z.label[v / w][v % w] = id;
        }
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
