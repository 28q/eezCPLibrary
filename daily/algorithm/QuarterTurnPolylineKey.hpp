// https://28q.github.io/eezCPLibrary/daily/algorithm/QuarterTurnPolylineKey.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuarterTurnPolylineKey.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
using PolylineDifference = std::pair<std::int64_t, std::int64_t>;
inline std::vector<PolylineDifference> quarter_turn_polyline_key(const std::vector<Cell> &p) {
  if (p.empty()) {
    throw std::invalid_argument("vertices");
  }
  std::vector<PolylineDifference> d;
  for (std::size_t i = 1; i < p.size(); ++i) {
    d.emplace_back(std::int64_t(p[i].r) - p[i - 1].r, std::int64_t(p[i].c) - p[i - 1].c);
  }
  auto best = d;
  for (int k = 0; k < 2; ++k) {
    for (int t = 0; t < 4; ++t) {
      best = std::min(best, d);
      for (auto &v : d) {
        v = {-v.second, v.first};
      }
    }
    std::reverse(d.begin(), d.end());
    for (auto &v : d) {
      v = {-v.first, -v.second};
    }
  }
  return best;
}
} // namespace eez::daily::board
