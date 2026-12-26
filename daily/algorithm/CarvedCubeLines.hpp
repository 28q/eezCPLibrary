// https://28q.github.io/eezCPLibrary/daily/algorithm/CarvedCubeLines.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarvedCubeLines.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <set>
namespace eez::daily::board {
class CarvedCubeLines {
  int n;
  std::set<std::array<int, 3>> gone;
  std::array<std::map<std::pair<int, int>, int>, 3> counts;
  std::int64_t holes = 0;

public:
  explicit CarvedCubeLines(int size) : n(size) {
    if (n < 2) {
      throw std::invalid_argument("side < 2");
    }
  }
  std::int64_t erase(int x, int y, int z) {
    std::array p{x, y, z};
    for (int a : p) {
      if (a < 0 || a >= n) {
        throw std::out_of_range("voxel");
      }
    }
    if (gone.insert(p).second) {
      for (int i = 0; i < 3; ++i) {
        if (++counts[i][{p[(i + 1) % 3], p[(i + 2) % 3]}] == n) {
          ++holes;
        }
      }
    }
    return holes;
  }
};
} // namespace eez::daily::board
