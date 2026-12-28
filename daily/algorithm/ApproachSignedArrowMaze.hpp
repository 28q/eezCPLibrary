// https://28q.github.io/eezCPLibrary/daily/algorithm/ApproachSignedArrowMaze.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ApproachSignedArrowMaze.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
using ArrowSigns = std::array<unsigned, 4>;
inline std::optional<std::vector<Cell>>
approach_signed_arrow_maze(const std::vector<std::vector<ArrowSigns>> &a, Cell s, int f, Cell g) {
  auto [h, w] = detail::shape(a);
  if (std::int64_t(h) * w > std::numeric_limits<int>::max() / 4) {
    throw std::length_error("state index");
  }
  auto ok = [&](Cell p) { return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w; };
  if (!ok(s) || !ok(g) || f < 0 || f > 3) {
    throw std::invalid_argument("endpoint/heading");
  }
  for (auto &r : a) {
    for (auto &v : r) {
      for (auto b : v) {
        if (b > 7) {
          throw std::invalid_argument("mask");
        }
      }
    }
  }
  auto step = [](Cell p, int d) { return Cell{p.r + detail::dr[d], p.c + detail::dc[d]}; };
  auto p = step(s, f);
  if (!ok(p)) {
    return {};
  }
  int st = 4 * (p.r * w + p.c) + f;
  std::vector<int> par(4 * h * w, -2), q{st};
  par[st] = -1;
  for (std::size_t i = 0; i < q.size(); ++i) {
    int z = q[i], d = z % 4;
    Cell c{z / 4 / w, z / 4 % w};
    if (c == g) {
      std::vector<Cell> v;
      for (int u = z; u >= 0; u = par[u]) {
        v.push_back({u / 4 / w, u / 4 % w});
      }
      v.push_back(s);
      std::reverse(v.begin(), v.end());
      return v;
    }
    for (int t = 0; t < 3; ++t) {
      if (a[c.r][c.c][d] >> t & 1U) {
        int k = (d + t + 3) % 4;
        auto b = step(c, k);
        if (ok(b)) {
          int j = 4 * (b.r * w + b.c) + k;
          if (par[j] == -2) {
            par[j] = z;
            q.push_back(j);
          }
        }
      }
    }
  }
  return {};
}
} // namespace eez::daily::board
