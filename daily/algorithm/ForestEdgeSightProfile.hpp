// https://28q.github.io/eezCPLibrary/daily/algorithm/ForestEdgeSightProfile.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForestEdgeSightProfile.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ForestSight {
  int visible;
  std::uint64_t max_score;
  std::vector<std::vector<std::uint64_t>> score;
};
inline ForestSight forest_edge_sight_profile(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  ForestSight out{0, 0,
                  std::vector<std::vector<std::uint64_t>>(h, std::vector<std::uint64_t>(w, 1))};
  std::vector<bool> seen(h * w);
  auto scan = [&](int n, auto at) {
    std::vector<int> st;
    for (int i = 0; i < n; ++i) {
      auto p = at(i);
      while (!st.empty()) {
        auto q = at(st.back());
        if (a[q.r][q.c] >= a[p.r][p.c]) {
          break;
        }
        st.pop_back();
      }
      int dist = st.empty() ? i : i - st.back();
      if (st.empty() && !seen[p.r * w + p.c]) {
        seen[p.r * w + p.c] = true;
        ++out.visible;
      }
      out.score[p.r][p.c] *= dist;
      st.push_back(i);
    }
  };
  for (int r = 0; r < h; ++r) {
    scan(w, [&](int i) { return Cell{r, i}; });
    scan(w, [&](int i) { return Cell{r, w - 1 - i}; });
  }
  for (int c = 0; c < w; ++c) {
    scan(h, [&](int i) { return Cell{i, c}; });
    scan(h, [&](int i) { return Cell{h - 1 - i, c}; });
  }
  for (auto &r : out.score) {
    for (auto v : r) {
      out.max_score = std::max(out.max_score, v);
    }
  }
  return out;
}
} // namespace eez::daily::board
