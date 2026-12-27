// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPhaseTorusTraffic.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPhaseTorusTraffic.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TorusTrafficResult {
  std::vector<std::string> board;
  std::optional<int> stationary_tick;
};
inline TorusTrafficResult two_phase_torus_traffic(std::vector<std::string> a, int limit) {
  auto [h, w] = detail::shape(a);
  if (limit < 0) {
    throw std::invalid_argument("tick limit");
  }
  for (auto &r : a) {
    for (auto c : r) {
      if (c != '.' && c != '>' && c != 'v') {
        throw std::invalid_argument("traffic");
      }
    }
  }
  for (int step = 0; step < limit; ++step) {
    bool moved = false;
    for (int d = 0; d < 2; ++d) {
      auto b = a;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          char ch = d ? 'v' : '>';
          if (a[r][c] != ch) {
            continue;
          }
          int nr = d ? (r + 1) % h : r, nc = d ? c : (c + 1) % w;
          if (a[nr][nc] == '.') {
            b[nr][nc] = ch;
            b[r][c] = '.';
            moved = true;
          }
        }
      }
      a.swap(b);
    }
    if (!moved) {
      return {std::move(a), step + 1};
    }
  }
  return {std::move(a), {}};
}
} // namespace eez::daily::board
