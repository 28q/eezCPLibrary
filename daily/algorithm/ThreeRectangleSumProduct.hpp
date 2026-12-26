// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRectangleSumProduct.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRectangleSumProduct.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> three_rectangle_sum_product(const Bits &a) {
  auto [h, w] = detail::shape(a);
  if (h > 50 || w > 50) {
    throw std::length_error("side");
  }
  std::vector<std::vector<int>> p(h + 1, std::vector<int>(w + 1));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      char x = a[i][j];
      if (x < '0' || x > '9') {
        throw std::invalid_argument("digit");
      }
      p[i + 1][j + 1] = p[i][j + 1] + p[i + 1][j] - p[i][j] + (x - '0');
    }
  }
  if (h * w < 3) {
    return std::nullopt;
  }
  auto sum = [&](int i, int j, int k, int l) { return p[k][l] - p[i][l] - p[k][j] + p[i][j]; };
  std::int64_t ans = 0;
  int s = p[h][w];
  auto test = [&](int x, int y) { ans = std::max(ans, std::int64_t(x) * y * (s - x - y)); };
  for (int i = 1; i < h; ++i) {
    for (int j = i + 1; j < h; ++j) {
      test(p[i][w], sum(i, 0, j, w));
    }
  }
  for (int i = 1; i < w; ++i) {
    for (int j = i + 1; j < w; ++j) {
      test(p[h][i], sum(0, i, h, j));
    }
  }
  for (int i = 1; i < h; ++i) {
    for (int j = 1; j < w; ++j) {
      int tl = p[i][j], tr = p[i][w] - tl, bl = p[h][j] - tl, br = s - tl - tr - bl;
      test(tl, tr);
      test(bl, br);
      test(tl, bl);
      test(tr, br);
    }
  }
  return ans;
}
} // namespace eez::daily::board
