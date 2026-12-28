// https://28q.github.io/eezCPLibrary/daily/algorithm/FilledPolygonInkGroups.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FilledPolygonInkGroups.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct InkPolygonPoint {
  int x, y;
};
struct InkGroups {
  int count;
  std::vector<int> label;
};
inline InkGroups filled_polygon_ink_groups(const std::vector<std::vector<InkPolygonPoint>> &p) {
  using P = InkPolygonPoint;
  using I = std::int64_t;
  auto side = [](P a, P b, P c) {
    I z = I(b.x - a.x) * (c.y - a.y) - I(b.y - a.y) * (c.x - a.x);
    return (z > 0) - (z < 0);
  };
  auto seg = [&](P a, P b, P c, P d) {
    auto sep = [](int x, int y, int v, int w) {
      return std::max(std::min(x, y), std::min(v, w)) > std::min(std::max(x, y), std::max(v, w));
    };
    return !sep(a.x, b.x, c.x, d.x) && !sep(a.y, b.y, c.y, d.y) &&
           side(a, b, c) * side(a, b, d) <= 0 && side(c, d, a) * side(c, d, b) <= 0;
  };
  auto inside = [&](auto const &a, P q) {
    bool f = false;
    for (std::size_t i = 0, j = a.size() - 1; i < a.size(); j = i++) {
      auto u = a[j], v = a[i];
      if (u.y > v.y) {
        std::swap(u, v);
      }
      if (u.y <= q.y && q.y < v.y && side(u, v, q) > 0) {
        f = !f;
      }
    }
    return f;
  };
  auto touch = [&](auto const &a, auto const &b) {
    for (std::size_t i = 0; i < a.size(); ++i) {
      for (std::size_t j = 0; j < b.size(); ++j) {
        if (seg(a[i], a[(i + 1) % a.size()], b[j], b[(j + 1) % b.size()])) {
          return true;
        }
      }
    }
    return inside(a, b[0]) || inside(b, a[0]);
  };
  int n = int(p.size());
  std::vector<int> ds(n, -1);
  auto root = [&](int v) {
    int r = v;
    while (ds[r] >= 0) {
      r = ds[r];
    }
    while (v != r) {
      int j = ds[v];
      ds[v] = r;
      v = j;
    }
    return r;
  };
  for (int i = 0; i < n; ++i) {
    if (p[i].size() < 3) {
      throw std::invalid_argument("polygon");
    }
    for (auto t : p[i]) {
      if (std::abs(I(t.x)) > 1000000 || std::abs(I(t.y)) > 1000000) {
        throw std::out_of_range("coordinate");
      }
    }
    for (int j = 0; j < i; ++j) {
      int a = root(i), b = root(j);
      if (a == b || !touch(p[i], p[j])) {
        continue;
      }
      if (ds[a] > ds[b]) {
        std::swap(a, b);
      }
      ds[a] += ds[b];
      ds[b] = a;
    }
  }
  InkGroups z{0, std::vector<int>(n)};
  std::vector<int> id(n, -1);
  for (int i = 0; i < n; ++i) {
    auto r = root(i);
    if (id[r] < 0) {
      id[r] = z.count++;
    }
    z.label[i] = id[r];
  }
  return z;
}
} // namespace eez::daily::board
