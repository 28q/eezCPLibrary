// https://28q.github.io/eezCPLibrary/daily/algorithm/PairIntersectionInscribedSquare.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairIntersectionInscribedSquare.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SquareHost {
  int x0, y0, x1, y1;
};
struct HostSquareWitness {
  std::int64_t side;
  int x, y;
  std::size_t first, second;
};
inline std::optional<HostSquareWitness>
pair_intersection_inscribed_square(const std::vector<SquareHost> &a) {
  std::optional<HostSquareWitness> z;
  for (std::size_t i = 0; i < a.size(); ++i) {
    auto p = a[i];
    if (p.x0 > p.x1 || p.y0 > p.y1) {
      throw std::invalid_argument("bounds");
    }
    for (std::size_t j = 0; j < i; ++j) {
      auto q = a[j];
      int x = std::max(p.x0, q.x0), y = std::max(p.y0, q.y0);
      auto side =
          std::min(std::int64_t(std::min(p.x1, q.x1)) - x, std::int64_t(std::min(p.y1, q.y1)) - y);
      if (side > 0 && (!z || side > z->side)) {
        z = HostSquareWitness{side, x, y, j, i};
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
