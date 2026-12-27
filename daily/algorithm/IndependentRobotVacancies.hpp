// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRobotVacancies.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRobotVacancies.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct RobotVacancies {
  long double expected;
  std::vector<std::vector<long double>> vacant;
};
inline RobotVacancies independent_robot_vacancies(int h, int w, int k) {
  if (h <= 0 || w <= 0 || std::int64_t(h) * w > 256 || k < 0) {
    throw std::invalid_argument("size/turns");
  }
  int n = h * w;
  std::vector<std::vector<int>> adj(n);
  for (int v = 0; v < n; ++v) {
    for (int d = 0; d < 4; ++d) {
      int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
      if (r >= 0 && r < h && c >= 0 && c < w) {
        adj[v].push_back(r * w + c);
      }
    }
    if (adj[v].empty()) {
      adj[v].push_back(v);
    }
  }
  RobotVacancies out{0, std::vector<std::vector<long double>>(h, std::vector<long double>(w, 1))};
  for (int s = 0; s < n; ++s) {
    std::vector<long double> a(n), b(n);
    a[s] = 1;
    for (int t = 0; t < k; ++t) {
      std::fill(b.begin(), b.end(), 0);
      for (int v = 0; v < n; ++v) {
        long double p = a[v] / static_cast<long double>(adj[v].size());
        for (int u : adj[v]) {
          b[u] += p;
        }
      }
      a.swap(b);
    }
    for (int v = 0; v < n; ++v) {
      out.vacant[v / w][v % w] *= 1 - a[v];
    }
  }
  for (auto const &row : out.vacant) {
    for (auto x : row) {
      out.expected += x;
    }
  }
  return out;
}
} // namespace eez::daily::board
