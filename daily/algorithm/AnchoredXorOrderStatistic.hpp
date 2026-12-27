// https://28q.github.io/eezCPLibrary/daily/algorithm/AnchoredXorOrderStatistic.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchoredXorOrderStatistic.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<std::uint32_t, Cell>
anchored_xor_order_statistic(const std::vector<std::vector<std::uint32_t>> &a, std::size_t k) {
  auto [h, w] = detail::shape(a);
  if (k < 1 || k > std::size_t(h * w)) {
    throw std::out_of_range("rank");
  }
  using U = std::uint32_t;
  std::vector<U> v(h * w), col(w);
  for (int r = 0; r < h; ++r) {
    U row = 0;
    for (int c = 0; c < w; ++c) {
      row ^= a[r][c];
      col[c] ^= row;
      v[r * w + c] = col[c];
    }
  }
  U mask = 0, value = 0;
  for (int bit = 31; bit >= 0; --bit) {
    U flag = U{1} << bit;
    std::size_t ones = 0;
    for (U x : v) {
      if ((x & mask) == value && (x & flag)) {
        ++ones;
      }
    }
    if (ones >= k) {
      value |= flag;
    } else {
      k -= ones;
    }
    mask |= flag;
  }
  int i = std::find(v.begin(), v.end(), value) - v.begin();
  return {value, Cell{i / w, i % w}};
}
} // namespace eez::daily::board
