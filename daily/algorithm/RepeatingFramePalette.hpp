// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingFramePalette.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingFramePalette.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class RepeatingFramePalette {
  int h, w, k;

public:
  RepeatingFramePalette(int a, int b, int p) : h(a), w(b), k(p) {
    if (std::min({a, b, p}) < 1) {
      throw std::invalid_argument("dimensions");
    }
  }
  int color(Cell p) const {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::out_of_range("cell");
    }
    return std::min({p.r, p.c, h - 1 - p.r, w - 1 - p.c}) % k;
  }
  std::vector<std::int64_t> counts() const {
    int m = std::min(h, w), f = m / 2;
    std::vector<std::int64_t> v(k);
    for (int i = 0; i < k && i < f; ++i) {
      std::int64_t q = 1 + (f - 1 - i) / k, first = 2 * (std::int64_t(h) + w - 4LL * i) - 4,
                   last = first - 8LL * k * (q - 1);
      v[i] = q * ((first + last) / 2);
    }
    if (m % 2) {
      v[f % k] += std::int64_t(std::max(h, w)) - m + 1;
    }
    return v;
  }
};
} // namespace eez::daily::board
