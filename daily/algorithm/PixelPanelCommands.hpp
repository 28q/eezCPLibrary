// https://28q.github.io/eezCPLibrary/daily/algorithm/PixelPanelCommands.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PixelPanelCommands.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class PixelPanelCommands {
  int h, w, count = 0;
  Bits b;

public:
  PixelPanelCommands(int rows, int cols) : h(rows), w(cols) {
    if (h <= 0 || w <= 0 || std::int64_t(h) * w > INT32_MAX - 1) {
      throw std::invalid_argument("panel");
    }
    b.assign(h, std::string(w, '0'));
  }
  void light(int rows, int cols) {
    if (rows < 0 || rows > h || cols < 0 || cols > w) {
      throw std::invalid_argument("lit rect");
    }
    for (int r = 0; r < rows; ++r) {
      for (int c = 0; c < cols; ++c) {
        if (b[r][c] == '0') {
          b[r][c] = '1';
          ++count;
        }
      }
    }
  }
  void row_right(int r, std::uint64_t shift) {
    if (r < 0 || r >= h) {
      throw std::out_of_range("panel row");
    }
    int d = shift % w;
    std::rotate(b[r].begin(), b[r].end() - d, b[r].end());
  }
  void column_down(int c, std::uint64_t shift) {
    if (c < 0 || c >= w) {
      throw std::out_of_range("panel column");
    }
    int d = shift % h;
    std::string buf(h, '0');
    for (int r = 0; r < h; ++r) {
      buf[(std::int64_t(r) + d) % h] = b[r][c];
    }
    for (int r = 0; r < h; ++r) {
      b[r][c] = buf[r];
    }
  }
  const Bits &pixels() const { return b; }
  int lit() const { return count; }
};
} // namespace eez::daily::board
