// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialOminoRectangle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialOminoRectangle.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline bool adversarial_omino_rectangle(int x, int h, int w) {
  if (x <= 0 || h <= 0 || w <= 0) {
    throw std::invalid_argument("positive dimensions");
  }
  int a = std::min(h, w), b = std::max(h, w);
  if (x >= 7 || std::int64_t(a) * b % x || x > b || (x + 1) / 2 > a) {
    return false;
  }
  if (x == 3) {
    return a >= 2;
  }
  if (x == 4) {
    return a >= 3;
  }
  if (x == 5) {
    return a >= 3 && !(a == 3 && b == 5);
  }
  if (x == 6) {
    return a >= 4;
  }
  return true;
}
} // namespace eez::daily::board
