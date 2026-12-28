// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualConnectedDistricts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualConnectedDistricts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DistrictAudit {
  std::vector<int> area, components;
  bool equal_connected;
};
inline DistrictAudit equal_connected_districts(const Matrix &g, int k) {
  if (k < 1) {
    throw std::invalid_argument("district count");
  }
  auto [h, w] = detail::shape(g);
  DistrictAudit z{std::vector<int>(k), std::vector<int>(k), true};
  std::vector<bool> seen(h * w);
  for (int p = 0; p < h * w; ++p) {
    int c = g[p / w][p % w];
    if (c < 0 || c >= k) {
      throw std::invalid_argument("label");
    }
    if (seen[p]) {
      continue;
    }
    ++z.components[c];
    std::vector<int> q{p};
    seen[p] = true;
    for (std::size_t j = 0; j < q.size(); ++j) {
      int u = q[j];
      ++z.area[c];
      for (int d = 0; d < 4; ++d) {
        int r = u / w + detail::dr[d], s = u % w + detail::dc[d];
        if (r >= 0 && r < h && s >= 0 && s < w && !seen[r * w + s] && g[r][s] == c) {
          seen[r * w + s] = true;
          q.push_back(r * w + s);
        }
      }
    }
  }
  for (int i = 0; i < k; ++i) {
    if (z.components[i] != 1 || z.area[i] != z.area[0]) {
      z.equal_connected = false;
    }
  }
  return z;
}
} // namespace eez::daily::board
