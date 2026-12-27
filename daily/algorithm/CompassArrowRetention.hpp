// https://28q.github.io/eezCPLibrary/daily/algorithm/CompassArrowRetention.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompassArrowRetention.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::pair<int, Bits>> compass_arrow_retention(const Bits &a) {
  auto [h, w] = detail::shape(a);
  std::vector<int> l(h, w), r(h, -1), t(w, h), b(w, -1);
  std::string dirs = "^>v<";
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (a[i][j] != '.') {
        if (dirs.find(a[i][j]) == std::string::npos) {
          throw std::invalid_argument("arrow");
        }
        l[i] = std::min(l[i], j);
        r[i] = std::max(r[i], j);
        t[j] = std::min(t[j], i);
        b[j] = std::max(b[j], i);
      }
    }
  }
  Bits out = a;
  int cost = 0;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (a[i][j] != '.') {
        bool has[] = {t[j]<i, r[i]> j, b[j] > i, l[i] < j};
        if (has[dirs.find(a[i][j])]) {
          continue;
        }
        int d = 0;
        while (d < 4 && !has[d]) {
          ++d;
        }
        if (d == 4) {
          return {};
        }
        out[i][j] = dirs[d];
        ++cost;
      }
    }
  }
  return std::pair{cost, out};
}
} // namespace eez::daily::board
