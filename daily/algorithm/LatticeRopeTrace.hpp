// https://28q.github.io/eezCPLibrary/daily/algorithm/LatticeRopeTrace.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatticeRopeTrace.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
#include <set>
namespace eez::daily::board {
struct LatticeRope {
  std::vector<Cell> knots;
  std::set<std::pair<int, int>> tail;
};
inline LatticeRope lattice_rope_trace(int k, const std::vector<std::pair<char, int>> &commands,
                                      int limit = 10000000) {
  if (k < 1 || limit < 0) {
    throw std::invalid_argument("rope bounds");
  }
  LatticeRope out{std::vector<Cell>(k, Cell{0, 0}), {{0, 0}}};
  int remain = limit;
  for (auto [ch, n] : commands) {
    auto d = std::string_view("URDL").find(ch);
    if (d == std::string_view::npos || n < 0) {
      throw std::invalid_argument("rope move");
    }
    if (n > remain) {
      throw std::length_error("rope steps");
    }
    remain -= n;
    for (int j = 0; j < n; ++j) {
      auto &p = out.knots[0];
      p.r += detail::dr[d];
      p.c += detail::dc[d];
      for (int i = 1; i < k; ++i) {
        auto z = out.knots[i - 1];
        auto &v = out.knots[i];
        int y = z.r - v.r, x = z.c - v.c;
        if (std::max(std::abs(y), std::abs(x)) <= 1) {
          break;
        }
        v.r += (y > 0) - (y < 0);
        v.c += (x > 0) - (x < 0);
      }
      auto q = out.knots.back();
      out.tail.emplace(q.r, q.c);
    }
  }
  return out;
}
} // namespace eez::daily::board
