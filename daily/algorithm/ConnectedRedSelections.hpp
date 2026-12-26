// https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedRedSelections.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedRedSelections.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_set>
namespace eez::daily::board {
inline std::size_t connected_red_selections(const Bits &allowed, int k) {
  auto [h, w] = detail::bits(allowed);
  if (h > 8 || w > 8 || k < 1 || k > 8) {
    throw std::invalid_argument("board or count limit");
  }
  std::uint64_t avail = 0, left = 0, right = 0;
  std::unordered_set<std::uint64_t> layer;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      auto b = std::uint64_t(1) << (r * w + c);
      if (c) {
        left |= b;
      }
      if (c + 1 < w) {
        right |= b;
      }
      if (allowed[r][c] == '1') {
        avail |= b;
        layer.insert(b);
      }
    }
  }
  for (int s = 1; s < k && !layer.empty(); ++s) {
    std::unordered_set<std::uint64_t> next;
    for (auto m : layer) {
      auto adj = (((m & left) >> 1) | ((m & right) << 1) | (m << w) | (m >> w)) & avail & ~m;
      while (adj) {
        auto b = adj & -adj;
        next.insert(m | b);
        adj -= b;
      }
    }
    layer.swap(next);
  }
  return layer.size();
}
} // namespace eez::daily::board
