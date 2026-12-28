// https://28q.github.io/eezCPLibrary/daily/algorithm/RaggedDiagonalVisit.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaggedDiagonalVisit.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> ragged_diagonal_visit(const std::vector<int> &lengths) {
  if (lengths.size() > std::size_t(std::numeric_limits<int>::max() - 1)) {
    throw std::length_error("rows");
  }
  int h = lengths.size();
  std::size_t bags = 0;
  for (int i = 0; i < h; ++i) {
    if (lengths[i] < 0) {
      throw std::invalid_argument("length");
    }
    if (lengths[i]) {
      bags = std::max(bags, std::size_t(i) + lengths[i]);
    }
  }
  std::vector<std::vector<Cell>> b(bags);
  for (int i = h - 1; i >= 0; --i) {
    for (int j = 0; j < lengths[i]; ++j) {
      b[std::size_t(i) + j].push_back({i, j});
    }
  }
  std::vector<Cell> z;
  for (auto &row : b) {
    z.insert(z.end(), row.begin(), row.end());
  }
  return z;
}
} // namespace eez::daily::board
