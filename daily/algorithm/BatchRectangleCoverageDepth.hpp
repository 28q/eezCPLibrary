// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchRectangleCoverageDepth.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchRectangleCoverageDepth.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct ClosedCoverageRect {
  int x0, y0, x1, y1;
};
inline std::vector<int> batch_rectangle_coverage_depth(const std::vector<ClosedCoverageRect> &a,
                                                       const std::vector<Cell> &p) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 4) ||
      p.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {
    throw std::length_error("size");
  }
  using E = std::array<int, 4>;
  std::vector<E> events;
  std::vector<int> ys;
  for (auto r : a) {
    if (r.x0 > r.x1 || r.y0 > r.y1) {
      throw std::invalid_argument("bounds");
    }
    events.push_back({r.x0, 0, r.y0, r.y1});
    events.push_back({r.x1, 2, r.y0, r.y1});
  }
  for (int i = 0; i < int(p.size()); ++i) {
    ys.push_back(p[i].r);
    events.push_back({p[i].c, 1, p[i].r, i});
  }
  std::sort(events.begin(), events.end());
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  std::vector<int> bit(ys.size() + 1), z(p.size());
  auto add = [&](int i, int v) {
    for (++i; i < int(bit.size()); i += i & -i) {
      bit[i] += v;
    }
  };
  for (auto e : events) {
    int i = std::lower_bound(ys.begin(), ys.end(), e[2]) - ys.begin();
    if (e[1] == 1) {
      int x = 0;
      for (++i; i; i -= i & -i) {
        x += bit[i];
      }
      z[e[3]] = x;
    } else {
      int r = std::upper_bound(ys.begin(), ys.end(), e[3]) - ys.begin();
      int t = e[1] == 0 ? 1 : -1;
      add(i, t);
      add(r, -t);
    }
  }
  return z;
}
} // namespace eez::daily::board
