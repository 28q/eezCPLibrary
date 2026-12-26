// https://28q.github.io/eezCPLibrary/daily/algorithm/RotateSettlingBox.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotateSettlingBox.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Bits rotate_settling_box(const Bits &box) {
  auto [h, w] = detail::shape(box);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  Bits out(w, std::string(h, '.'));
  for (int i = 0; i < h; ++i) {
    int vacant = w - 1;
    for (int j = w - 1; j >= 0; --j) {
      switch (box[i][j]) {
      case '*':
        out[j][h - 1 - i] = '*';
        vacant = j - 1;
        break;
      case '#':
        out[vacant--][h - 1 - i] = '#';
        break;
      case '.':
        break;
      default:
        throw std::invalid_argument("bad box");
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
