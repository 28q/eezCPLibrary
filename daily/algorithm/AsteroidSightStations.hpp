// https://28q.github.io/eezCPLibrary/daily/algorithm/AsteroidSightStations.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsteroidSightStations.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
#include <numeric>
namespace eez::daily::board {
struct SightStations {
  std::vector<int> visible;
  std::vector<int> best;
};
inline SightStations asteroid_sight_stations(const std::vector<Cell> &points) {
  using I = std::int64_t;
  if (points.size() > std::size_t(INT32_MAX)) {
    throw std::length_error("stations");
  }
  int n = points.size();
  SightStations out{std::vector<int>(n), {}};
  int high = -1;
  for (int i = 0; i < n; ++i) {
    std::set<std::pair<I, I>> dirs;
    for (int j = 0; j < n; ++j) {
      if (i != j) {
        I a = I(points[j].r) - points[i].r, b = I(points[j].c) - points[i].c,
          g = std::gcd(std::abs(a), std::abs(b));
        if (!g) {
          throw std::invalid_argument("duplicate station");
        }
        dirs.emplace(a / g, b / g);
      }
    }
    out.visible[i] = dirs.size();
    if (out.visible[i] > high) {
      high = out.visible[i];
      out.best.clear();
    }
    if (out.visible[i] == high) {
      out.best.push_back(i);
    }
  }
  return out;
}
} // namespace eez::daily::board
