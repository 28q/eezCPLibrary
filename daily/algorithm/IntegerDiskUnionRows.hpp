// https://28q.github.io/eezCPLibrary/daily/algorithm/IntegerDiskUnionRows.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntegerDiskUnionRows.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct IntegerRowDisk {
  int x, y, r;
};
struct IntegerDiskRowUnion {
  std::map<std::int64_t, std::vector<std::pair<std::int64_t, std::int64_t>>> rows;
  std::uint64_t count = 0;
};
inline IntegerDiskRowUnion integer_disk_union_rows(const std::vector<IntegerRowDisk> &a) {
  using I = std::int64_t;
  IntegerDiskRowUnion z;
  for (auto p : a) {
    if (p.r < 0) {
      throw std::invalid_argument("radius");
    }
    I dx = p.r, r2 = I(p.r) * p.r;
    for (I y = 0; y <= p.r; ++y) {
      while (dx * dx > r2 - y * y) {
        --dx;
      }
      auto span = std::pair{I(p.x) - dx, I(p.x) + dx};
      z.rows[I(p.y) + y].push_back(span);
      if (y) {
        z.rows[I(p.y) - y].push_back(span);
      }
    }
  }
  for (auto &kv : z.rows) {
    auto &v = kv.second;
    std::sort(v.begin(), v.end());
    std::size_t n = 0;
    for (auto x : v) {
      if (n && x.first <= v[n - 1].second + 1) {
        v[n - 1].second = std::max(v[n - 1].second, x.second);
      } else {
        v[n++] = x;
      }
    }
    v.resize(n);
    for (auto [l, r] : v) {
      auto len = std::uint64_t(r - l + 1);
      if (len > std::numeric_limits<std::uint64_t>::max() - z.count) {
        throw std::overflow_error("lattice count");
      }
      z.count += len;
    }
  }
  return z;
}
} // namespace eez::daily::board
