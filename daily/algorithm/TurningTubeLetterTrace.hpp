// https://28q.github.io/eezCPLibrary/daily/algorithm/TurningTubeLetterTrace.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TurningTubeLetterTrace.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TubeTrace {
  std::string letters;
  int cells;
};
inline std::optional<TubeTrace> turning_tube_letter_trace(const std::vector<std::string> &a) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    return {};
  }
  for (auto &row : a) {
    for (char ch : row) {
      if (ch != ' ' && ch != '|' && ch != '-' && ch != '+' && !(ch >= 'A' && ch <= 'Z')) {
        throw std::invalid_argument("tube cell");
      }
    }
  }
  int c = -1;
  for (int j = 0; j < w; ++j) {
    if (a[0][j] != ' ') {
      if (c >= 0) {
        return {};
      }
      c = j;
    }
  }
  if (c < 0) {
    return {};
  }
  int r = 0, d = 2;
  TubeTrace out{"", 0};
  std::vector<unsigned char> seen(h * w);
  auto usable = [&](int y, int x) { return y >= 0 && x >= 0 && y < h && x < w && a[y][x] != ' '; };
  while (usable(r, c)) {
    if (seen[r * w + c] >> d & 1) {
      return {};
    }
    seen[r * w + c] |= 1 << d;
    if (out.cells == INT32_MAX) {
      throw std::overflow_error("trace length");
    }
    ++out.cells;
    char ch = a[r][c];
    if (ch >= 'A' && ch <= 'Z') {
      out.letters += ch;
    }
    if (ch == '+') {
      int nd = -1;
      for (int z : {(d + 1) % 4, (d + 3) % 4}) {
        if (usable(r + detail::dr[z], c + detail::dc[z])) {
          if (nd >= 0) {
            return {};
          }
          nd = z;
        }
      }
      if (nd < 0) {
        return {};
      }
      d = nd;
    }
    r += detail::dr[d];
    c += detail::dc[d];
  }
  return out;
}
} // namespace eez::daily::board
