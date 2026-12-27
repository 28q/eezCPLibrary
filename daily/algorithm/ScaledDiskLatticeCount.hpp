// https://28q.github.io/eezCPLibrary/daily/algorithm/ScaledDiskLatticeCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScaledDiskLatticeCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint64_t scaled_disk_lattice_count(int x, int y, int radius, int scale,
                                               std::size_t cap = 2000000) {
  using I = std::int64_t;
  if (scale <= 0 || radius < 0 || radius > 1000000000 || std::abs(I(x)) > 1000000000 ||
      std::abs(I(y)) > 1000000000) {
    throw std::invalid_argument("disk");
  }
  auto floor = [&](I v) { return v / scale - (v % scale < 0); };
  auto ceil = [&](I v) { return -floor(-v); };
  I lo = ceil(I(x) - radius), hi = floor(I(x) + radius);
  if (hi >= lo && std::uint64_t(hi - lo + 1) > cap) {
    throw std::length_error("disk columns");
  }
  std::uint64_t ans = 0;
  for (I i = lo; i <= hi; ++i) {
    I dx = i * scale - x, z = I(radius) * radius - dx * dx, l = 0, r = I(radius) + 1;
    while (r - l > 1) {
      I m = (l + r) / 2;
      if (m * m <= z) {
        l = m;
      } else {
        r = m;
      }
    }
    I count = floor(I(y) + l) - ceil(I(y) - l) + 1;
    ans += std::uint64_t(count);
  }
  return ans;
}
} // namespace eez::daily::board
