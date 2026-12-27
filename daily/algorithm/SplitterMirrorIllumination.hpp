// https://28q.github.io/eezCPLibrary/daily/algorithm/SplitterMirrorIllumination.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplitterMirrorIllumination.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct MirrorIllumination {
  Matrix directions;
  int count;
};
inline MirrorIllumination splitter_mirror_illumination(const std::vector<std::string> &a, Cell s,
                                                       int d) {
  auto [h, w] = detail::shape(a);
  if (s.r < 0 || s.c < 0 || s.r >= h || s.c >= w || d < 0 || d > 3) {
    throw std::invalid_argument("beam entry");
  }
  for (auto &r : a) {
    if (r.find_first_not_of("./\\|-") != std::string::npos) {
      throw std::invalid_argument("optic");
    }
  }
  MirrorIllumination z{Matrix(h, std::vector<int>(w)), 0};
  std::vector<std::array<int, 3>> q{{s.r, s.c, d}};
  while (!q.empty()) {
    auto [r, c, k] = q.back();
    q.pop_back();
    int &seen = z.directions[r][c];
    if (seen >> k & 1) {
      continue;
    }
    if (!seen) {
      ++z.count;
    }
    seen |= 1 << k;
    auto send = [&](int dir) {
      int y = r + detail::dr[dir], x = c + detail::dc[dir];
      if (y >= 0 && x >= 0 && y < h && x < w) {
        q.push_back({y, x, dir});
      }
    };
    char ch = a[r][c];
    if (ch == '/') {
      send(k ^ 1);
    } else if (ch == '\\') {
      send(k ^ 3);
    } else if (ch == '|' && k % 2) {
      send(0);
      send(2);
    } else if (ch == '-' && k % 2 == 0) {
      send(1);
      send(3);
    } else {
      send(k);
    }
  }
  return z;
}
} // namespace eez::daily::board
