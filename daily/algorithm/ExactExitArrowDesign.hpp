// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactExitArrowDesign.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactExitArrowDesign.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Bits> exact_exit_arrow_design(int h, int w, int k) {
  if (h < 1 || w < 1 || std::int64_t(h) * w > INT32_MAX - 1 || k < 0 || k > h * w) {
    throw std::invalid_argument("escaping count");
  }
  int n = h * w;
  if (n - k == 1) {
    return {};
  }
  auto point = [&](int i) {
    int r = i / w, c = i % w;
    return Cell{r, r % 2 ? w - 1 - c : c};
  };
  Bits a(h, std::string(w, 'N'));
  for (int i = 0; i < n; ++i) {
    Cell p = point(i);
    if (i == 0 && k) {
      continue;
    }
    Cell q = point(i < k || i == n - 1 ? i - 1 : i + 1);
    a[p.r][p.c] = q.r < p.r ? 'N' : q.r > p.r ? 'S' : q.c < p.c ? 'W' : 'E';
  }
  return a;
}
} // namespace eez::daily::board
