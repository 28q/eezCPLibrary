// https://28q.github.io/eezCPLibrary/daily/algorithm/SchematicNumberContacts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SchematicNumberContacts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct SchematicContactNumber {
  int row, begin, end;
  std::uint64_t value;
};
struct SchematicNumberMap {
  std::vector<SchematicContactNumber> numbers;
  std::map<std::pair<int, int>, std::vector<int>> symbols;
  std::uint64_t sum = 0;
};
inline SchematicNumberMap schematic_number_contacts(const std::vector<std::string> &a) {
  auto [h, w] = detail::shape(a);
  auto digit = [](char c) { return c >= '0' && c <= '9'; };
  SchematicNumberMap out;
  for (int r = 0; r < h; ++r) {
    for (int j = 0; j < w;) {
      if (!digit(a[r][j])) {
        ++j;
        continue;
      }
      int l = j;
      std::uint64_t val = 0;
      while (j < w && digit(a[r][j])) {
        int d = a[r][j++] - '0';
        if (val > (UINT64_MAX - d) / 10) {
          throw std::overflow_error("number");
        }
        val = 10 * val + d;
      }
      int id = out.numbers.size();
      out.numbers.push_back({r, l, j, val});
      bool any = false;
      for (int y = std::max(0, r - 1); y <= std::min(h - 1, r + 1); ++y) {
        for (int x = std::max(0, l - 1); x <= std::min(w - 1, j); ++x) {
          if (a[y][x] != '.' && !digit(a[y][x])) {
            out.symbols[{y, x}].push_back(id);
            any = true;
          }
        }
      }
      if (any) {
        if (out.sum > UINT64_MAX - val) {
          throw std::overflow_error("contact sum");
        }
        out.sum += val;
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
