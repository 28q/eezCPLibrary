// https://28q.github.io/eezCPLibrary/daily/algorithm/EmptyPointFrame.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EmptyPointFrame.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct EmptyPointFrame {
  std::uint64_t area;
  Cell low, high;
};
inline std::optional<EmptyPointFrame> empty_point_frame(const std::vector<Cell> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 3)) {
    throw std::length_error("points");
  }
  using I = std::int64_t;
  const I none = std::numeric_limits<I>::min();
  std::vector<std::pair<int, int>> p;
  std::vector<int> ys;
  for (auto v : a) {
    p.emplace_back(v.c, v.r);
    ys.push_back(v.r);
  }
  std::sort(p.begin(), p.end());
  if (std::adjacent_find(p.begin(), p.end()) != p.end()) {
    throw std::invalid_argument("duplicate");
  }
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  int n = ys.size();
  std::vector<I> d(2 * n, none);
  auto ix = [&](int y) { return int(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
  auto maxx = [&](int l, int r) {
    I v = none;
    for (l += n, r += n; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        v = std::max(v, d[l++]);
      }
      if (r & 1) {
        v = std::max(v, d[--r]);
      }
    }
    return v;
  };
  std::optional<EmptyPointFrame> z;
  for (int i = 0; i < int(p.size());) {
    int j = i;
    while (j < int(p.size()) && p[j].first == p[i].first) {
      ++j;
    }
    for (int k = i + 1; k < j; ++k) {
      int l = ix(p[k - 1].second), r = ix(p[k].second);
      I x = d[l + n];
      if (x != none && x == d[r + n] && maxx(l + 1, r) < x) {
        auto area = std::uint64_t(p[i].first - x) * std::uint64_t(I(ys[r]) - ys[l]);
        if (!z || z->area < area) {
          z = EmptyPointFrame{area, {ys[l], int(x)}, {ys[r], p[i].first}};
        }
      }
    }
    for (int k = i; k < j; ++k) {
      int u = ix(p[k].second) + n;
      d[u] = p[i].first;
      while (u > 1) {
        u /= 2;
        d[u] = std::max(d[2 * u], d[2 * u + 1]);
      }
    }
    i = j;
  }
  return z;
}
} // namespace eez::daily::board
