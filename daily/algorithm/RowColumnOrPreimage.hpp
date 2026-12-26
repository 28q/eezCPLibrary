// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnOrPreimage.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnOrPreimage.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<Bits> row_column_or_preimage(const Bits &g) {
  auto [h, w] = detail::bits(g);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  std::vector<bool> row(h, true), col(w, true), on_row(h), on_col(w);
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (g[i][j] == '0') {
        row[i] = false;
        col[j] = false;
      }
    }
  }
  Bits out(h, std::string(w, '0'));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if (row[i] && col[j]) {
        out[i][j] = '1';
        on_row[i] = true;
        on_col[j] = true;
      }
    }
  }
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      if ((on_row[i] || on_col[j]) != (g[i][j] == '1')) {
        return std::nullopt;
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
