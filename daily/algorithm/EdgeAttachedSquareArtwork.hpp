// https://28q.github.io/eezCPLibrary/daily/algorithm/EdgeAttachedSquareArtwork.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EdgeAttachedSquareArtwork.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>

namespace eez::daily::board {
struct AttachedSquareArtwork {
  std::vector<Cell> tiles;
  int height, width;
};
inline std::optional<AttachedSquareArtwork>
edge_attached_square_artwork(const std::vector<std::pair<int, int>> &ops) {
  if (ops.size() >= std::size_t(std::numeric_limits<int>::max() - 1)) {
    throw std::length_error("tiles");
  }
  AttachedSquareArtwork z{{Cell{0, 0}}, 1, 1};
  std::set<std::pair<int, int>> used{{0, 0}};
  int a = 0, b = 0, c = 0, d = 0;
  for (auto [i, t] : ops) {
    if (i < 0 || i >= int(z.tiles.size()) || t < 0 || t > 3) {
      throw std::invalid_argument("attachment");
    }
    auto p = z.tiles[i];
    p.r += (t == 1) - (t == 3);
    p.c += (t == 2) - (t == 0);
    if (!used.emplace(p.r, p.c).second) {
      return {};
    }
    z.tiles.push_back(p);
    a = std::min(a, p.r);
    b = std::max(b, p.r);
    c = std::min(c, p.c);
    d = std::max(d, p.c);
  }
  z.height = b - a + 1;
  z.width = d - c + 1;
  return z;
}
} // namespace eez::daily::board
