// https://28q.github.io/eezCPLibrary/daily/algorithm/BaselineCirclePacking.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BaselineCirclePacking.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct BaselineCircleLayout {
  long double width;
  std::vector<long double> x;
};
inline BaselineCircleLayout baseline_circle_packing(const std::vector<long double> &r) {
  if (r.size() > 9) {
    throw std::length_error("at most 9");
  }
  if (r.empty()) {
    return {0, {}};
  }
  for (auto v : r) {
    if (!std::isfinite(v) || v <= 0) {
      throw std::invalid_argument("positive radius");
    }
  }
  int n = r.size();
  std::vector<int> p(n);
  for (int i = 0; i < n; ++i) {
    p[i] = i;
  }
  BaselineCircleLayout ans{std::numeric_limits<long double>::infinity(), {}};
  do {
    std::vector<long double> x(n);
    long double width = 0;
    for (int i = 0; i < n; ++i) {
      int u = p[i];
      x[u] = r[u];
      for (int j = 0; j < i; ++j) {
        int v = p[j];
        x[u] = std::max(x[u], x[v] + 2 * std::sqrt(r[u]) * std::sqrt(r[v]));
      }
      width = std::max(width, x[u] + r[u]);
    }
    if (width < ans.width) {
      ans = {width, std::move(x)};
    }
  } while (std::next_permutation(p.begin(), p.end()));
  return ans;
}
} // namespace eez::daily::board
