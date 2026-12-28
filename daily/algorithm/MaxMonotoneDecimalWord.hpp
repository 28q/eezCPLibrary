// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMonotoneDecimalWord.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxMonotoneDecimalWord.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::string> max_monotone_decimal_word(const Bits &a) {
  auto [h, w] = detail::shape(a);
  auto less = [](auto const &u, auto const &v) {
    return u.size() != v.size() ? u.size() < v.size() : u < v;
  };
  std::vector<std::string> d(w);
  std::string best;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char x = a[r][c];
      if (x < '0' || x > '9') {
        d[c].clear();
        continue;
      }
      if (c && less(d[c], d[c - 1])) {
        d[c] = d[c - 1];
      }
      if (d[c] == "0") {
        d[c].clear();
      }
      d[c] += x;
      if (less(best, d[c])) {
        best = d[c];
      }
    }
  }
  if (best.empty()) {
    return {};
  }
  return best;
}
} // namespace eez::daily::board
