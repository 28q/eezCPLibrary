// https://28q.github.io/eezCPLibrary/daily/algorithm/DragonCurveUnitSquares.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DragonCurveUnitSquares.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
struct DragonStroke {
  Cell start;
  int direction, generation;
};
inline std::size_t dragon_curve_unit_squares(const std::vector<DragonStroke> &curves) {
  using Pt = std::pair<std::int64_t, std::int64_t>;
  std::set<Pt> marked;
  constexpr int dr[] = {0, -1, 0, 1}, dc[] = {1, 0, -1, 0};
  for (auto [s, d, g] : curves) {
    if (d < 0 || d >= 4 || g < 0 || g > 20) {
      throw std::invalid_argument("directions or generation");
    }
    std::vector<int> steps{d};
    steps.reserve(std::size_t(1) << g);
    for (int i = 0; i < g; ++i) {
      for (int k = static_cast<int>(steps.size()) - 1; k >= 0; --k) {
        steps.push_back((steps[k] + 1) % 4);
      }
    }
    auto [r, c] = Pt{s.r, s.c};
    marked.insert({r, c});
    for (int v : steps) {
      r += dr[v];
      c += dc[v];
      marked.insert({r, c});
    }
  }
  std::size_t result = 0;
  for (auto [r, c] : marked) {
    if (marked.contains({r + 1, c}) && marked.contains({r, c + 1}) &&
        marked.contains({r + 1, c + 1})) {
      ++result;
    }
  }
  return result;
}
} // namespace eez::daily::board
