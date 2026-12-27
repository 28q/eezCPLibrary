// https://28q.github.io/eezCPLibrary/daily/algorithm/InfiniteNeighborhoodImage.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InfiniteNeighborhoodImage.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
struct InfiniteDigitalImage {
  bool background;
  std::set<std::pair<std::int64_t, std::int64_t>> exceptions;
};
inline InfiniteDigitalImage infinite_neighborhood_image(bool bg, const std::vector<Cell> &points,
                                                        const std::string &table, int steps) {
  if (steps < 0 || table.size() != 512 || table.find_first_not_of("01") != std::string::npos) {
    throw std::invalid_argument("image rule");
  }
  using P = std::pair<std::int64_t, std::int64_t>;
  std::set<P> a;
  for (auto p : points) {
    a.emplace(p.r, p.c);
  }
  for (int step = 0; step < steps; ++step) {
    bool next = table[bg ? 511 : 0] == '1';
    std::set<P> candidate, b;
    for (auto [r, c] : a) {
      for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
          candidate.emplace(r + y, c + x);
        }
      }
    }
    for (auto [r, c] : candidate) {
      int mask = 0;
      for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
          mask = 2 * mask + (bg != bool(a.count({r + y, c + x})));
        }
      }
      if ((table[mask] == '1') != next) {
        b.emplace(r, c);
      }
    }
    a.swap(b);
    bg = next;
  }
  return {bg, std::move(a)};
}
} // namespace eez::daily::board
