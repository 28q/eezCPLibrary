// https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixCommandSurvival.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixCommandSurvival.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<int> suffix_command_survival(int h, int w, Cell start, const std::string &word) {
  if (h <= 0 || w <= 0 || start.r < 0 || start.c < 0 || start.r >= h || start.c >= w) {
    throw std::invalid_argument("start");
  }
  if (word.size() > std::size_t(INT32_MAX / 2 - 2)) {
    throw std::length_error("commands");
  }
  int l = word.size();
  std::vector<Cell> p(l + 1);
  for (int i = 0; i < l; ++i) {
    auto q = p[i];
    switch (word[i]) {
    case 'U':
      --q.r;
      break;
    case 'D':
      ++q.r;
      break;
    case 'L':
      --q.c;
      break;
    case 'R':
      ++q.c;
      break;
    default:
      throw std::invalid_argument("command");
    }
    p[i + 1] = q;
  }
  std::vector<int> rr(2 * l + 1, l + 1), cc = rr, ans(l);
  auto get = [&](const auto &v, std::int64_t k) { return k < -l || k > l ? l + 1 : v[int(k) + l]; };
  for (int i = l - 1; i >= 0; --i) {
    rr[p[i + 1].r + l] = cc[p[i + 1].c + l] = i + 1;
    auto [r, c] = p[i];
    ans[i] =
        std::min({get(rr, std::int64_t(r) - start.r - 1), get(rr, std::int64_t(r) + h - start.r),
                  get(cc, std::int64_t(c) - start.c - 1), get(cc, std::int64_t(c) + w - start.c)}) -
        i - 1;
  }
  return ans;
}
} // namespace eez::daily::board
