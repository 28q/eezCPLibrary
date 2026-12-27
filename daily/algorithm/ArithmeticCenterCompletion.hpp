// https://28q.github.io/eezCPLibrary/daily/algorithm/ArithmeticCenterCompletion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArithmeticCenterCompletion.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::pair<int, int> arithmetic_center_completion(const Matrix &a) {
  if (detail::shape(a) != detail::Shape{3, 3}) {
    throw std::invalid_argument("3 by 3");
  }
  using I = std::int64_t;
  int base = 0;
  for (int i : {0, 2}) {
    base += (I(a[i][0]) + a[i][2] == 2LL * a[i][1]);
    base += (I(a[0][i]) + a[2][i] == 2LL * a[1][i]);
  }
  std::map<int, int> cnt;
  for (auto [u, v] : std::array<std::pair<Cell, Cell>, 4>{
           {{{0, 0}, {2, 2}}, {{0, 1}, {2, 1}}, {{0, 2}, {2, 0}}, {{1, 0}, {1, 2}}}}) {
    I sum = I(a[u.r][u.c]) + a[v.r][v.c];
    if (sum % 2 == 0) {
      ++cnt[int(sum / 2)];
    }
  }
  int value = 0, hit = 0;
  for (auto [x, f] : cnt) {
    if (f > hit) {
      hit = f;
      value = x;
    }
  }
  return {base + hit, value};
}
} // namespace eez::daily::board
