// https://28q.github.io/eezCPLibrary/daily/algorithm/OverwritingRookStream.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverwritingRookStream.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<std::vector<int>, std::vector<Cell>>
overwriting_rook_stream(int h, int w, const std::vector<Cell> &p) {
  if (h < 0 || w < 0) {
    throw std::invalid_argument("size");
  }
  std::map<int, int> row, col;
  std::vector<int> counts;
  counts.reserve(p.size());
  for (auto [r, c] : p) {
    if (r < 0 || r >= h || c < 0 || c >= w) {
      throw std::invalid_argument("position");
    }
    if (auto t = row.find(r); t != row.end()) {
      col.erase(t->second);
      row.erase(t);
    }
    if (auto t = col.find(c); t != col.end()) {
      row.erase(t->second);
      col.erase(t);
    }
    row.emplace(r, c);
    col.emplace(c, r);
    counts.push_back(int(row.size()));
  }
  std::vector<Cell> last;
  for (auto [r, c] : row) {
    last.push_back({r, c});
  }
  return {std::move(counts), std::move(last)};
}
} // namespace eez::daily::board
