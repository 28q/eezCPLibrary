// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRowsAfterColumnFlips.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRowsAfterColumnFlips.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct UniformRowClass {
  std::string flip;
  std::vector<int> rows;
};
inline UniformRowClass uniform_rows_after_column_flips(const Bits &a) {
  auto [h, w] = detail::bits(a);
  std::map<std::string, std::vector<int>> groups;
  for (int r = 0; r < h; ++r) {
    auto s = a[r];
    if (w && s[0] == '1') {
      for (char &v : s) {
        v = v == '1' ? '0' : '1';
      }
    }
    groups[s].push_back(r);
  }
  UniformRowClass ans;
  for (auto &[s, v] : groups) {
    if (v.size() > ans.rows.size()) {
      ans.flip = s;
      ans.rows = std::move(v);
    }
  }
  return ans;
}
} // namespace eez::daily::board
