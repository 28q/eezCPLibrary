// https://28q.github.io/eezCPLibrary/daily/algorithm/CylindricalOtherContinents.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CylindricalOtherContinents.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CylindricalContinents {
  int home;
  std::vector<std::pair<int, Cell>> other;
};
inline CylindricalContinents cylindrical_other_continents(const Bits &a, Cell s) {
  auto [h, w] = detail::shape(a);
  if (s.r < 0 || s.r >= h || s.c < 0 || s.c >= w) {
    throw std::out_of_range("origin");
  }
  char land = a[s.r][s.c];
  std::vector<bool> seen(h * w);
  auto flood = [&](int p) {
    std::vector<int> q{p};
    seen[p] = true;
    for (std::size_t j = 0; j < q.size(); ++j) {
      for (int d = 0; d < 4; ++d) {
        int r = q[j] / w + detail::dr[d], c = q[j] % w + detail::dc[d];
        if (c < 0) {
          c = w - 1;
        } else if (c == w) {
          c = 0;
        }
        if (r >= 0 && r < h && a[r][c] == land && !seen[r * w + c]) {
          seen[r * w + c] = true;
          q.push_back(r * w + c);
        }
      }
    }
    return int(q.size());
  };
  CylindricalContinents z{flood(s.r * w + s.c), {}};
  for (int p = 0; p < h * w; ++p) {
    if (!seen[p] && a[p / w][p % w] == land) {
      z.other.push_back({flood(p), {p / w, p % w}});
    }
  }
  std::stable_sort(z.other.begin(), z.other.end(),
                   [](auto &u, auto &v) { return u.first > v.first; });
  return z;
}
} // namespace eez::daily::board
