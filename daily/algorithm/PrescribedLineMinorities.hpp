// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedLineMinorities.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedLineMinorities.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Bits> prescribed_line_minorities(int h, int w, int a, int b) {
  if (h < 1 || w < 1 || std::int64_t(h) * w >= std::numeric_limits<int>::max()) {
    throw std::invalid_argument("shape");
  }
  if (a < 0 || a > w / 2 || b < 0 || b > h / 2) {
    return std::nullopt;
  }
  Bits out(h, std::string(w, '0'));
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if ((r < b) == (c < a)) {
        out[r][c] = '1';
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
