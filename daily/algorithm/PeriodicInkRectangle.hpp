// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicInkRectangle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicInkRectangle.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class PeriodicInkRectangle {
  int h_, w_;
  std::vector<std::vector<int>> pref_;
  std::int64_t origin(std::int64_t r, std::int64_t c) const {
    auto i = r / h_, j = c / w_, y = r % h_, x = c % w_;
    return i * j * pref_[h_][w_] + i * pref_[h_][x] + j * pref_[y][w_] + pref_[y][x];
  }

public:
  explicit PeriodicInkRectangle(const Bits &tile) {
    auto [h, w] = detail::bits(tile);
    if (!h || !w) {
      throw std::invalid_argument("empty tile");
    }
    h_ = h;
    w_ = w;
    pref_.assign(h + 1, std::vector<int>(w + 1));
    for (int r = 0; r < h; ++r) {
      int row = 0;
      for (int c = 0; c < w; ++c) {
        row += tile[r][c] == '1';
        pref_[r + 1][c + 1] = pref_[r][c + 1] + row;
      }
    }
  }
  std::int64_t count(std::int64_t top, std::int64_t left, std::int64_t bottom,
                     std::int64_t right) const {
    if (top < 0 || left < 0 || bottom < top || right < left || bottom > 1000000001 ||
        right > 1000000001) {
      throw std::invalid_argument("rectangle");
    }
    return (origin(bottom, right) - origin(top, right)) -
           (origin(bottom, left) - origin(top, left));
  }
};
} // namespace eez::daily::board
