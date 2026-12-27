// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowToggleCorridor.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowToggleCorridor.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class TwoRowToggleCorridor {
  int w;
  Bits taken;
  std::int64_t bad = 0;

public:
  explicit TwoRowToggleCorridor(int width) : w(width) {
    if (w <= 0) {
      throw std::invalid_argument("width");
    }
    taken.assign(2, std::string(w, '0'));
  }
  bool connected() const { return !bad && taken[0][0] == '0' && taken[1][w - 1] == '0'; }
  bool toggle(Cell a) {
    auto [r, c] = a;
    if (r < 0 || r > 1 || c < 0 || c >= w) {
      throw std::out_of_range("cell");
    }
    bool add = taken[r][c] == '0';
    for (int j = std::max(0, c - 1); j <= std::min(w - 1, c + 1); ++j) {
      if (taken[1 - r][j] == '1') {
        bad += add ? 1 : -1;
      }
    }
    taken[r][c] = add ? '1' : '0';
    return connected();
  }
};
} // namespace eez::daily::board
