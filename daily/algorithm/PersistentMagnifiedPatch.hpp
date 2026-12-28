// https://28q.github.io/eezCPLibrary/daily/algorithm/PersistentMagnifiedPatch.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PersistentMagnifiedPatch.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <set>

namespace eez::daily::board {
inline std::vector<Cell> persistent_magnified_patch(const Bits &a) {
  auto [h, w] = detail::shape(a);
  if (h > 20 || w > 20) {
    throw std::length_error("20x20");
  }
  if (!h || !w) {
    return {};
  }
  for (auto &r : a) {
    for (char v : r) {
      if (v != 'B' && v != 'W') {
        throw std::invalid_argument("B/W");
      }
    }
  }
  std::set<std::array<char, 4>> pal;
  for (int i = 0; i < std::max(h - 1, 1); ++i) {
    for (int j = 0; j < std::max(w - 1, 1); ++j) {
      pal.insert({a[i][j], a[i][std::min(w - 1, j + 1)], a[std::min(h - 1, i + 1)][j],
                  a[std::min(h - 1, i + 1)][std::min(w - 1, j + 1)]});
    }
  }
  std::vector<Cell> best;
  for (auto p : pal) {
    for (int x = 0; x <= h; ++x) {
      for (int y = 0; y <= w; ++y) {
        std::vector<bool> ok(h * w);
        for (int r = 0; r < h; ++r) {
          for (int c = 0; c < w; ++c) {
            ok[r * w + c] = a[r][c] == p[2 * (r >= x) + (c >= y)];
          }
        }
        for (int s = 0; s < h * w; ++s) {
          if (ok[s]) {
            std::vector<Cell> q{{s / w, s % w}};
            ok[s] = false;
            for (std::size_t i = 0; i < q.size(); ++i) {
              for (int d = 0; d < 4; ++d) {
                int r = q[i].r + detail::dr[d], c = q[i].c + detail::dc[d];
                if (r >= 0 && r < h && c >= 0 && c < w && ok[r * w + c]) {
                  ok[r * w + c] = false;
                  q.push_back({r, c});
                }
              }
            }
            if (q.size() > best.size()) {
              best = std::move(q);
            }
          }
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
