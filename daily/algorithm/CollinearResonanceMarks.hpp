// https://28q.github.io/eezCPLibrary/daily/algorithm/CollinearResonanceMarks.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CollinearResonanceMarks.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ResonanceMarks {
  Bits cells;
  int count;
};
inline ResonanceMarks collinear_resonance_marks(const std::vector<std::string> &a,
                                                char empty = '.') {
  auto [h, w] = detail::shape(a);
  std::map<char, std::vector<Cell>> group;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] != empty) {
        group[a[r][c]].push_back({r, c});
      }
    }
  }
  ResonanceMarks z{Bits(h, std::string(w, '0')), 0};
  for (auto &[ch, v] : group) {
    (void)ch;
    for (auto p : v) {
      for (auto q : v) {
        if (p != q) {
          std::int64_t r = 2LL * p.r - q.r, c = 2LL * p.c - q.c;
          if (r >= 0 && c >= 0 && r < h && c < w && z.cells[r][c] == '0') {
            z.cells[r][c] = '1';
            ++z.count;
          }
        }
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
