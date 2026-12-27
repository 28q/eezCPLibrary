// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromaticAxisSubsets.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromaticAxisSubsets.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
struct AxisMonoSelection {
  int area, value;
  std::vector<int> rows, columns;
};
inline std::optional<AxisMonoSelection> monochromatic_axis_subsets(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  int A = std::min(h, w), B = std::max(h, w);
  if (!A) {
    return std::nullopt;
  }
  if (A > 20) {
    throw std::length_error("short side");
  }
  AxisMonoSelection best{0, 0, {}, {}};
  for (unsigned mask = 1; mask < (1u << A); ++mask) {
    std::vector<int> sel;
    for (int i = 0; i < A; ++i) {
      if (mask >> i & 1) {
        sel.push_back(i);
      }
    }
    std::unordered_map<int, std::vector<int>> cols;
    for (int j = 0; j < B; ++j) {
      int val = h <= w ? a[sel[0]][j] : a[j][sel[0]];
      bool ok = true;
      for (int i : sel) {
        if ((h <= w ? a[i][j] : a[j][i]) != val) {
          ok = false;
          break;
        }
      }
      if (ok) {
        cols[val].push_back(j);
      }
    }
    for (auto &[v, cs] : cols) {
      int n = static_cast<int>(sel.size() * cs.size());
      if (n > best.area) {
        best = {n, v, h <= w ? sel : cs, h <= w ? cs : sel};
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
