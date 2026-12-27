// https://28q.github.io/eezCPLibrary/daily/algorithm/IrregularKeypadStroke.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IrregularKeypadStroke.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
namespace eez::daily::board {
struct KeypadStrokeResult {
  std::string keys;
  std::vector<Cell> ends;
};
inline KeypadStrokeResult irregular_keypad_stroke(const std::vector<std::string> &a, Cell p,
                                                  const std::vector<std::string> &moves) {
  auto [h, w] = detail::shape(a);
  if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w || a[p.r][p.c] == ' ') {
    throw std::invalid_argument("keypad start");
  }
  KeypadStrokeResult out;
  for (auto &word : moves) {
    for (char ch : word) {
      auto d = std::string_view("URDL").find(ch);
      if (d == std::string_view::npos) {
        throw std::invalid_argument("key direction");
      }
      int r = p.r + detail::dr[d], c = p.c + detail::dc[d];
      if (r >= 0 && c >= 0 && r < h && c < w && a[r][c] != ' ') {
        p = {r, c};
      }
    }
    out.keys += a[p.r][p.c];
    out.ends.push_back(p);
  }
  return out;
}
} // namespace eez::daily::board
