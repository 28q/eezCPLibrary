// https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanStationPair.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanStationPair.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct StationPairPlacement {
  std::int64_t cost;
  Cell first, second;
};
inline std::optional<StationPairPlacement> manhattan_station_pair(const Matrix &a, int unit) {
  auto [h, w] = detail::shape(a);
  if (unit < 0) {
    throw std::invalid_argument("negative unit cost");
  }
  using L = std::int64_t;
  using P = std::pair<L, int>;
  std::optional<StationPairPlacement> best;
  for (bool reverse : {false, true}) {
    const P none{std::numeric_limits<L>::max(), -1};
    std::vector<P> up(w, none);
    for (int r = 0; r < h; ++r) {
      P left = none;
      for (int j = 0; j < w; ++j) {
        int c = reverse ? w - 1 - j : j;
        P old = std::min(left, up[j]);
        L d = L(unit) * (L(r) + j);
        if (old.second >= 0) {
          L v = old.first + a[r][c] + d;
          if (!best || v < best->cost) {
            best = StationPairPlacement{v, {old.second / w, old.second % w}, {r, c}};
          }
        }
        up[j] = left = std::min(old, P{L(a[r][c]) - d, r * w + c});
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
