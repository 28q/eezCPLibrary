// https://28q.github.io/eezCPLibrary/daily/algorithm/TranslatedMaskOverlap.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TranslatedMaskOverlap.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MaskTranslation {
  int overlap;
  Cell translation;
};
inline MaskTranslation translated_mask_overlap(const Bits &a, const Bits &b) {
  auto points = [](const Bits &g) {
    auto [h, w] = detail::bits(g);
    std::vector<Cell> p;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (g[i][j] == '1') {
          p.push_back({i, j});
        }
      }
    }
    return p;
  };
  auto p = points(a), q = points(b);
  std::map<std::pair<int, int>, int> hits;
  for (auto s : p) {
    for (auto t : q) {
      ++hits[{t.r - s.r, t.c - s.c}];
    }
  }
  MaskTranslation result{0, {0, 0}};
  for (auto [v, k] : hits) {
    if (k > result.overlap) {
      result = {k, {v.first, v.second}};
    }
  }
  return result;
}
} // namespace eez::daily::board
