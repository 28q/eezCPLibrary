// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSingleCellCut.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSingleCellCut.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MonotoneCellCut {
  bool already_disconnected;
  std::optional<Cell> cell;
};
inline MonotoneCellCut monotone_single_cell_cut(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int n = h * w;
  if (!n) {
    return {true, {}};
  }
  std::vector<bool> from(n), to(n);
  for (int i = 0; i < n; ++i) {
    from[i] =
        a[i / w][i % w] == '1' && (i == 0 || (i >= w && from[i - w]) || (i % w && from[i - 1]));
  }
  if (!from.back()) {
    return {true, {}};
  }
  std::vector<int> num(h + w - 1), who(h + w - 1);
  for (int i = n - 1; i >= 0; --i) {
    int r = i / w, c = i % w;
    to[i] = a[r][c] == '1' && (i == n - 1 || (r + 1 < h && to[i + w]) || (c + 1 < w && to[i + 1]));
    if (from[i] && to[i]) {
      ++num[r + c];
      who[r + c] = i;
    }
  }
  for (int d = 1; d + 1 < int(num.size()); ++d) {
    if (num[d] == 1) {
      return {false, Cell{who[d] / w, who[d] % w}};
    }
  }
  return {false, {}};
}
} // namespace eez::daily::board
