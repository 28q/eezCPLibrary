// https://28q.github.io/eezCPLibrary/daily/algorithm/NonqueenHamiltonJumps.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonqueenHamiltonJumps.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
inline std::optional<std::vector<Cell>> nonqueen_hamilton_jumps(int h, int w) {
  if (h < 1 || w < 1 || h > 20 || w > 20) {
    throw std::invalid_argument("pylon size");
  }
  bool flip = h > w;
  if (flip) {
    std::swap(h, w);
  }
  if (h == 1) {
    if (w == 1) {
      return std::vector<Cell>{{0, 0}};
    }
    return {};
  }
  if ((h == 2 && w <= 4) || (h == 3 && w == 3)) {
    return {};
  }
  std::vector<Cell> out;
  if (h == 4 && w == 4) {
    out = {{0, 0}, {1, 2}, {2, 0}, {0, 1}, {1, 3}, {2, 1}, {0, 2}, {2, 3},
           {3, 1}, {0, 3}, {3, 2}, {1, 1}, {3, 0}, {2, 2}, {1, 0}, {3, 3}};
  } else {
    for (int q = 2; q <= w - 2 && out.empty(); ++q) {
      for (int t = 1; t < w && out.empty(); ++t) {
        int delta = ((t - (h - 1) * q) % w + w) % w;
        if (std::gcd(t, w) != 1 || delta == 0 || delta == (h - 1) % w ||
            delta == (w - (h - 1) % w) % w) {
          continue;
        }
        for (int j = 0; j < w; ++j) {
          for (int i = 0; i < h; ++i) {
            out.push_back({i, (j * t + i * q) % w});
          }
        }
      }
    }
    if (out.empty()) {
      throw std::logic_error("missing bounded construction");
    }
  }
  if (flip) {
    for (auto &p : out) {
      std::swap(p.r, p.c);
    }
  }
  return out;
}
} // namespace eez::daily::board
