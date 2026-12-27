// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteManhattanTerritories.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteManhattanTerritories.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::optional<std::uint64_t>>
finite_manhattan_territories(const std::vector<Cell> &sites, std::uint64_t cap = 50000000) {
  using I = std::int64_t;
  if (sites.empty()) {
    return {};
  }
  I x = sites[0].c, X = x, y = sites[0].r, Y = y;
  for (auto p : sites) {
    x = std::min<I>(x, p.c);
    X = std::max<I>(X, p.c);
    y = std::min<I>(y, p.r);
    Y = std::max<I>(Y, p.r);
  }
  if (std::uint64_t(X - x + 1) > cap / std::uint64_t(Y - y + 1)) {
    throw std::length_error("Voronoi raster");
  }
  std::vector<std::optional<std::uint64_t>> res(sites.size(), 0);
  for (I r = y; r <= Y; ++r) {
    for (I c = x; c <= X; ++c) {
      I best = INT64_MAX;
      std::size_t who = sites.size();
      for (std::size_t i = 0; i < sites.size(); ++i) {
        I v = std::abs(r - sites[i].r) + std::abs(c - sites[i].c);
        if (v < best) {
          best = v;
          who = i;
        } else if (v == best) {
          who = sites.size();
        }
      }
      if (who == sites.size()) {
        continue;
      }
      if (r == y || r == Y || c == x || c == X) {
        res[who].reset();
      } else if (res[who]) {
        ++*res[who];
      }
    }
  }
  return res;
}
} // namespace eez::daily::board
