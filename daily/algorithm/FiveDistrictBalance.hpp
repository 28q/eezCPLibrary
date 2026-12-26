// https://28q.github.io/eezCPLibrary/daily/algorithm/FiveDistrictBalance.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveDistrictBalance.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct FiveDistricts {
  std::int64_t gap;
  Cell top;
  int d1, d2;
  std::array<std::int64_t, 5> sum;
};
inline FiveDistricts five_district_balance(const Matrix &a) {
  auto [n, w] = detail::shape(a);
  if (n < 3 || n > 30 || n != w) {
    throw std::invalid_argument("3..30 square");
  }
  std::vector<std::vector<std::int64_t>> pref(n, std::vector<std::int64_t>(n + 1));
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      if (a[i][j] < 0) {
        throw std::invalid_argument("population");
      }
      pref[i][j + 1] = pref[i][j] + a[i][j];
    }
  }
  FiveDistricts best{std::numeric_limits<std::int64_t>::max(), {}, 0, 0, {}};
  for (int r = 0; r < n; ++r) {
    for (int c = 0; c < n; ++c) {
      for (int d1 = 1; d1 <= c; ++d1) {
        for (int d2 = 1; d2 + c < n && r + d1 + d2 < n; ++d2) {
          std::array<std::int64_t, 5> s{};
          for (int i = 0; i < n; ++i) {
            int z = i - r, l, rgt;
            if (z < 0) {
              s[0] += pref[i][c + 1];
              s[1] += pref[i][n] - pref[i][c + 1];
              continue;
            }
            if (z > d1 + d2) {
              int p = c - d1 + d2;
              s[2] += pref[i][p];
              s[3] += pref[i][n] - pref[i][p];
              continue;
            }
            l = z <= d1 ? c - z : c - d1 + (z - d1);
            rgt = z <= d2 ? c + z : c + d2 - (z - d2);
            s[z < d1 ? 0 : 2] += pref[i][l];
            s[z <= d2 ? 1 : 3] += pref[i][n] - pref[i][rgt + 1];
            s[4] += pref[i][rgt + 1] - pref[i][l];
          }
          auto [lo, hi] = std::minmax_element(s.begin(), s.end());
          auto gap = *hi - *lo;
          if (gap < best.gap) {
            best = {gap, {r, c}, d1, d2, s};
          }
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
