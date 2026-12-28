// https://28q.github.io/eezCPLibrary/daily/algorithm/PolarEdgeJigsaw.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PolarEdgeJigsaw.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PolarEdgeAssembly {
  std::uint64_t count = 0;
  std::vector<std::pair<int, int>> example;
};
inline PolarEdgeAssembly polar_edge_jigsaw(int h, int w, const std::vector<std::string> &a) {
  int n = a.size();
  if (n > 9 || h < 1 || w < 1 || std::int64_t(h) * w != n) {
    throw std::invalid_argument("tiles");
  }
  std::vector<std::vector<std::string>> rot(n);
  for (int i = 0; i < n; ++i) {
    auto s = a[i];
    if (s.size() != 4) {
      throw std::invalid_argument("four edges");
    }
    for (char c : s) {
      if (!(c >= 'A' && c <= 'Z') && !(c >= 'a' && c <= 'z')) {
        throw std::invalid_argument("letter");
      }
    }
    do {
      rot[i].push_back(s);
      std::rotate(s.begin(), s.begin() + 1, s.end());
    } while (s != a[i]);
  }
  auto fits = [](char x, char y) { return (x >= 'a' ? x - 'a' + 'A' : x - 'A' + 'a') == y; };
  std::vector<std::pair<int, int>> path(n);
  std::vector<const std::string *> edge(n);
  PolarEdgeAssembly z;
  auto dfs = [&](auto &&self, int p, unsigned used) -> void {
    if (p == n) {
      if (z.count++ == 0) {
        z.example = path;
      }
      return;
    }
    for (int i = 0; i < n; ++i) {
      if (!(used >> i & 1U)) {
        for (int t = 0; t < int(rot[i].size()); ++t) {
          auto &e = rot[i][t];
          if ((p >= w && !fits((*edge[p - w])[2], e[0])) ||
              (p % w && !fits((*edge[p - 1])[1], e[3]))) {
            continue;
          }
          path[p] = {i, t};
          edge[p] = &e;
          self(self, p + 1, used | (1U << i));
        }
      }
    }
  };
  dfs(dfs, 0, 0);
  return z;
}
} // namespace eez::daily::board
