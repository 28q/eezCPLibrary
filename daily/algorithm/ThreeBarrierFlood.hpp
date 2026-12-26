// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBarrierFlood.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeBarrierFlood.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct ThreeBarrierPlan {
  int dry;
  std::array<Cell, 3> walls;
};
inline std::optional<ThreeBarrierPlan> three_barrier_flood(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h > 8 || w > 8) {
    throw std::invalid_argument("board exceeds 8x8");
  }
  std::vector<int> open;
  std::uint64_t dry = 0, source = 0, left = 0, right = 0;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int v = r * w + c;
      auto bit = std::uint64_t(1) << v;
      if (c) {
        left |= bit;
      }
      if (c + 1 < w) {
        right |= bit;
      }
      switch (a[r][c]) {
      case 0:
        dry |= bit;
        open.push_back(v);
        break;
      case 1:
        break;
      case 2:
        source |= bit;
        break;
      default:
        throw std::invalid_argument("cell");
      }
    }
  }
  if (open.size() < 3) {
    return std::nullopt;
  }
  ThreeBarrierPlan best{-1, {}};
  auto n = open.size();
  for (std::size_t i = 0; i < n; ++i) {
    for (auto j = i + 1; j < n; ++j) {
      for (auto k = j + 1; k < n; ++k) {
        std::uint64_t free = dry ^ ((std::uint64_t(1) << open[i]) | (std::uint64_t(1) << open[j]) |
                                    (std::uint64_t(1) << open[k])),
                      wet = source;
        for (;;) {
          auto near = ((wet & left) >> 1) | ((wet & right) << 1) | (wet >> w) | (wet << w);
          auto extended = wet | (near & free);
          if (extended == wet) {
            break;
          }
          wet = extended;
        }
        int score = std::popcount(free & ~wet);
        if (score > best.dry) {
          best = {score,
                  {{{open[i] / w, open[i] % w},
                    {open[j] / w, open[j] % w},
                    {open[k] / w, open[k] % w}}}};
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
