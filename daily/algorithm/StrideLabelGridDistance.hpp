// https://28q.github.io/eezCPLibrary/daily/algorithm/StrideLabelGridDistance.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideLabelGridDistance.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class StrideLabelGridDistance {
  int d;
  std::vector<std::int64_t> pref;

public:
  StrideLabelGridDistance(const Matrix &a, int stride) : d(stride) {
    auto [h, w] = detail::shape(a);
    if (d <= 0) {
      throw std::invalid_argument("stride");
    }
    int n = h * w;
    std::vector<Cell> pos(n + 1, {-1, -1});
    pref.resize(n + 1);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int v = a[r][c];
        if (v < 1 || v > n || pos[v].r != -1) {
          throw std::invalid_argument("labels");
        }
        pos[v] = {r, c};
      }
    }
    for (int j = 1; j <= n; ++j) {
      if (j > d) {
        auto p = pos[j], q = pos[j - d];
        pref[j] = pref[j - d] + std::abs(p.r - q.r) + std::abs(p.c - q.c);
      }
    }
  }
  std::int64_t distance(int l, int r) const {
    if (l < 1 || r < l || r >= static_cast<int>(pref.size()) || (r - l) % d) {
      throw std::invalid_argument("label range");
    }
    return pref[r] - pref[l];
  }
};
} // namespace eez::daily::board
