// https://28q.github.io/eezCPLibrary/daily/algorithm/EmptyBandGalaxyDistances.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EmptyBandGalaxyDistances.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint64_t empty_band_galaxy_distances(const Bits &a, std::uint64_t factor) {
  auto [h, w] = detail::bits(a);
  if (!factor) {
    throw std::invalid_argument("expansion");
  }
  std::vector<std::uint64_t> rows(h), cols(w);
  std::uint64_t n = 0, ans = 0;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '1') {
        ++rows[r];
        ++cols[c];
        ++n;
      }
    }
  }
  auto axis = [&](const auto &v) {
    std::uint64_t prev = 0;
    for (auto count : v) {
      prev += count;
      auto cross = prev * (n - prev), weight = count ? 1 : factor;
      if (cross && weight > (UINT64_MAX - ans) / cross) {
        throw std::overflow_error("distance sum");
      }
      ans += weight * cross;
    }
  };
  axis(rows);
  axis(cols);
  return ans;
}
} // namespace eez::daily::board
