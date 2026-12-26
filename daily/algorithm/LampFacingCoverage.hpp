// https://28q.github.io/eezCPLibrary/daily/algorithm/LampFacingCoverage.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampFacingCoverage.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct LampCoverage {
  int unlit;
  std::vector<int> rotations;
};
inline LampCoverage lamp_facing_coverage(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h > 8 || w > 8) {
    throw std::invalid_argument("board exceeds 8x8");
  }
  constexpr int dirs[] = {0, 1, 5, 3, 7, 15}, choices[] = {0, 4, 2, 4, 4, 1};
  std::vector<std::vector<std::uint64_t>> rays;
  int empty = 0;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      int x = a[r][c];
      if (x < 0 || x > 6) {
        throw std::invalid_argument("floor");
      }
      if (!x) {
        ++empty;
      } else if (x != 6) {
        if (rays.size() == 8) {
          throw std::invalid_argument("too many lamps");
        }
        std::vector<std::uint64_t> options;
        for (int rot = 0; rot < choices[x]; ++rot) {
          std::uint64_t lit = 0;
          for (int t = 0; t < 4; ++t) {
            if (!(dirs[x] >> t & 1)) {
              continue;
            }
            int d = (t + rot) % 4, i = r + detail::dr[d], j = c + detail::dc[d];
            while (i >= 0 && i < h && j >= 0 && j < w && a[i][j] != 6) {
              if (!a[i][j]) {
                lit |= std::uint64_t(1) << (i * w + j);
              }
              i += detail::dr[d];
              j += detail::dc[d];
            }
          }
          options.push_back(lit);
        }
        rays.push_back(options);
      }
    }
  }
  LampCoverage best{empty + 1, {}};
  std::vector<int> path(rays.size());
  auto search = [&](auto &&self, std::size_t at, std::uint64_t lit) -> void {
    if (at == rays.size()) {
      int lack = empty - std::popcount(lit);
      if (lack < best.unlit) {
        best = {lack, path};
      }
      return;
    }
    for (int r = 0; r < static_cast<int>(rays[at].size()); ++r) {
      path[at] = r;
      self(self, at + 1, lit | rays[at][r]);
    }
  };
  search(search, 0, 0);
  return best;
}
} // namespace eez::daily::board
