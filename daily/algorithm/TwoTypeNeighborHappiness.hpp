// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTypeNeighborHappiness.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTypeNeighborHappiness.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline int two_type_neighbor_happiness(int h, int w, int intro, int extro) {
  if (h < 0 || w < 0 || h > 5 || w > 5 || intro < 0 || intro > 6 || extro < 0 || extro > 6) {
    throw std::invalid_argument("housing dimensions");
  }
  if (!h || !w) {
    return 0;
  }
  if (w > h) {
    std::swap(w, h);
  }
  int s = 1;
  for (int i = 0; i < w; ++i) {
    s *= 3;
  }
  auto edge = [](int a, int b) { return !a || !b ? 0 : a == b ? (a == 1 ? -60 : 40) : -10; };
  std::vector<std::array<int, 5>> row(s);
  std::vector<int> is(s), es(s), base(s), vert(s * s);
  for (int i = 0; i < s; ++i) {
    int z = i;
    for (int k = 0; k < w; ++k, z /= 3) {
      int v = z % 3;
      row[i][k] = v;
      is[i] += (v == 1);
      es[i] += (v == 2);
      base[i] += (v == 1 ? 120 : v == 2 ? 40 : 0) + (k ? edge(v, row[i][k - 1]) : 0);
    }
  }
  for (int i = 0; i < s; ++i) {
    for (int j = 0; j < s; ++j) {
      for (int k = 0; k < w; ++k) {
        vert[i * s + j] += edge(row[i][k], row[j][k]);
      }
    }
  }
  std::vector<int> dp((intro + 1) * (extro + 1) * s, -1000000), next = dp;
  auto id = [&](int a, int b, int r) { return (a * (extro + 1) + b) * s + r; };
  dp[0] = 0;
  for (int step = 0; step < h; ++step) {
    std::fill(next.begin(), next.end(), -1000000);
    for (int a = 0; a <= intro; ++a) {
      for (int b = 0; b <= extro; ++b) {
        for (int prev = 0; prev < s; ++prev) {
          int x = dp[id(a, b, prev)];
          if (x < 0) {
            continue;
          }
          for (int j = 0; j < s; ++j) {
            if (a + is[j] <= intro && b + es[j] <= extro) {
              auto &dst = next[id(a + is[j], b + es[j], j)];
              dst = std::max(dst, x + base[j] + vert[prev * s + j]);
            }
          }
        }
      }
    }
    dp.swap(next);
  }
  return *std::max_element(dp.begin(), dp.end());
}
} // namespace eez::daily::board
