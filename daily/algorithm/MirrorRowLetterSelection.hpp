// https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorRowLetterSelection.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MirrorRowLetterSelection.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct MirrorRowLetterChoice {
  std::string word;
  std::vector<int> columns;
};
inline std::optional<MirrorRowLetterChoice> mirror_row_letter_selection(const Bits &g) {
  auto [h, w] = detail::shape(g);
  MirrorRowLetterChoice z{std::string(h, ' '), std::vector<int>(h)};
  for (int i = 0; i < (h + 1) / 2; ++i) {
    int j = h - 1 - i;
    std::array<int, 256> a, b;
    a.fill(-1);
    b.fill(-1);
    for (int c = w - 1; c >= 0; --c) {
      a[static_cast<unsigned char>(g[i][c])] = c;
      b[static_cast<unsigned char>(g[j][c])] = c;
    }
    int t = 0;
    while (t < 256 && (a[t] < 0 || b[t] < 0)) {
      ++t;
    }
    if (t == 256) {
      return {};
    }
    z.word[i] = z.word[j] = g[i][a[t]];
    z.columns[i] = a[t];
    z.columns[j] = b[t];
  }
  return z;
}
} // namespace eez::daily::board
