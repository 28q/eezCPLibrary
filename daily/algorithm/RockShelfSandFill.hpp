// https://28q.github.io/eezCPLibrary/daily/algorithm/RockShelfSandFill.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RockShelfSandFill.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
struct SandFill {
  std::set<std::pair<std::int64_t, std::int64_t>> sand;
  bool escaped = false;
};
inline SandFill rock_shelf_sand_fill(const std::vector<std::vector<Cell>> &lines, Cell source,
                                     bool floor, std::size_t cap = 5000000) {
  using I = std::int64_t;
  using P = std::pair<I, I>;
  std::set<P> solid;
  I low = source.r;
  auto mark = [&](I r, I c) {
    solid.emplace(r, c);
    if (solid.size() > cap) {
      throw std::length_error("sand cells");
    }
    low = std::max(low, r);
  };
  for (auto &v : lines) {
    if (v.empty()) {
      continue;
    }
    I r = v[0].r, c = v[0].c;
    mark(r, c);
    for (std::size_t i = 1; i < v.size(); ++i) {
      I y = v[i].r, x = v[i].c;
      if (y != r && x != c) {
        throw std::invalid_argument("diagonal rock");
      }
      int dr = (y > r) - (y < r), dc = (x > c) - (x < c);
      while (r != y || c != x) {
        r += dr;
        c += dc;
        mark(r, c);
      }
    }
  }
  SandFill out;
  P start{source.r, source.c};
  if (solid.count(start)) {
    return out;
  }
  std::vector<P> path{start};
  while (!path.empty()) {
    auto [r, c] = path.back();
    bool advanced = false;
    for (int dc : {0, -1, 1}) {
      I nr = r + 1, nc = c + dc;
      if (!floor && nr > low) {
        out.escaped = true;
        return out;
      }
      if ((!floor || nr < low + 2) && !solid.count({nr, nc})) {
        path.emplace_back(nr, nc);
        if (path.size() > cap) {
          throw std::length_error("sand depth");
        }
        advanced = true;
        break;
      }
    }
    if (!advanced) {
      solid.emplace(r, c);
      out.sand.emplace(r, c);
      if (solid.size() > cap) {
        throw std::length_error("sand cells");
      }
      path.pop_back();
    }
  }
  return out;
}
} // namespace eez::daily::board
