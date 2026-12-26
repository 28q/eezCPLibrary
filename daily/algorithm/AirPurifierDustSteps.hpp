// https://28q.github.io/eezCPLibrary/daily/algorithm/AirPurifierDustSteps.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirPurifierDustSteps.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::vector<std::int64_t>> air_purifier_dust_steps(const Matrix &a, int upper,
                                                                      int t) {
  auto [h, w] = detail::shape(a);
  if (h < 4 || w < 2 || upper < 1 || upper >= h - 2 || t < 0 || a[upper][0] || a[upper + 1][0]) {
    throw std::invalid_argument("filter or time");
  }
  std::vector<std::vector<std::int64_t>> dust;
  for (auto &row : a) {
    for (auto x : row) {
      if (x < 0) {
        throw std::invalid_argument("negative dust");
      }
    }
    dust.emplace_back(row.begin(), row.end());
  }
  for (int tick = 0; tick < t; ++tick) {
    auto next = dust;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        auto share = dust[i][j] / 5;
        if (share == 0) {
          continue;
        }
        for (int d = 0; d < 4; ++d) {
          int r = i + detail::dr[d], c = j + detail::dc[d];
          if (r < 0 || r >= h || c < 0 || c >= w || (c == 0 && (r == upper || r == upper + 1))) {
            continue;
          }
          next[i][j] -= share;
          next[r][c] += share;
        }
      }
    }
    for (int half = 0; half < 2; ++half) {
      int base = upper + half, end = half ? h - 1 : 0, dir = half ? 1 : -1;
      std::int64_t carry = 0;
      auto shift = [&](int r, int c) { std::swap(carry, next[r][c]); };
      for (int j = 1; j < w; ++j) {
        shift(base, j);
      }
      for (int i = base + dir; i != end + dir; i += dir) {
        shift(i, w - 1);
      }
      for (int j = w - 2; j >= 0; --j) {
        shift(end, j);
      }
      for (int i = end - dir; i != base; i -= dir) {
        shift(i, 0);
      }
    }
    dust = std::move(next);
  }
  return dust;
}
} // namespace eez::daily::board
