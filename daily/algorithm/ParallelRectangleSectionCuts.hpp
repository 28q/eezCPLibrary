// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelRectangleSectionCuts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelRectangleSectionCuts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct ParallelSectionCuts {
  int axis;
  std::vector<int> lines;
};
inline std::optional<ParallelSectionCuts>
parallel_rectangle_section_cuts(const std::vector<std::array<int, 4>> &boxes, int k) {
  if (k < 1) {
    throw std::invalid_argument("parts");
  }
  for (auto b : boxes) {
    if (b[0] >= b[2] || b[1] >= b[3]) {
      throw std::invalid_argument("rectangle");
    }
  }
  if (boxes.size() < std::size_t(k)) {
    return {};
  }
  for (int axis = 0; axis < 2; ++axis) {
    std::vector<std::pair<int, int>> v;
    for (auto b : boxes) {
      v.emplace_back(b[axis], b[axis + 2]);
    }
    std::sort(v.begin(), v.end());
    int end = v.front().second;
    ParallelSectionCuts res{axis, {}};
    for (std::size_t i = 1; i < v.size(); ++i) {
      if (end <= v[i].first && int(res.lines.size()) < k - 1) {
        res.lines.push_back(end);
      }
      end = std::max(end, v[i].second);
    }
    if (int(res.lines.size()) == k - 1) {
      return res;
    }
  }
  return {};
}
} // namespace eez::daily::board
