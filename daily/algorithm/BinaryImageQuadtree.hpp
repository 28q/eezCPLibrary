// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryImageQuadtree.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryImageQuadtree.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
namespace eez::daily::board {
inline std::string binary_image_quadtree(const Bits &g) {
  auto [h, w] = detail::bits(g);
  if (!h || h != w || !std::has_single_bit(static_cast<unsigned>(h))) {
    throw std::invalid_argument("square power of two");
  }
  std::vector<std::vector<int>> sum(h + 1, std::vector<int>(w + 1));
  for (int i = 0; i < h; ++i) {
    int row = 0;
    for (int j = 0; j < w; ++j) {
      row += g[i][j] == '1';
      sum[i + 1][j + 1] = sum[i][j + 1] + row;
    }
  }
  std::string out;
  auto encode = [&](auto &&self, int r, int c, int width) -> void {
    int ones = (sum[r + width][c + width] - sum[r][c + width]) - (sum[r + width][c] - sum[r][c]);
    if (ones == 0 || ones == width * width) {
      out.push_back(ones ? '1' : '0');
      return;
    }
    int k = width / 2;
    out.push_back('(');
    for (int i : {0, k}) {
      for (int j : {0, k}) {
        self(self, r + i, c + j, k);
      }
    }
    out.push_back(')');
  };
  encode(encode, 0, 0, h);
  return out;
}
inline Bits expand_binary_image_quadtree(int side, std::string_view code) {
  if (side <= 0 || !std::has_single_bit(static_cast<unsigned>(side)) ||
      std::int64_t(side) * side > std::numeric_limits<int>::max() - 1) {
    throw std::invalid_argument("size");
  }
  Bits g(side, std::string(side, '0'));
  std::size_t pos = 0;
  auto take = [&]() {
    if (pos == code.size()) {
      throw std::invalid_argument("incomplete image");
    }
    return code[pos++];
  };
  auto fill = [&](auto &&self, int r, int c, int n) -> void {
    char ch = take();
    if (ch == '0' || ch == '1') {
      for (int i = r; i < r + n; ++i) {
        std::fill_n(g[i].begin() + c, n, ch);
      }
      return;
    }
    if (ch != '(' || n == 1) {
      throw std::invalid_argument("bad image node");
    }
    int k = n / 2;
    for (int i : {0, k}) {
      for (int j : {0, k}) {
        self(self, r + i, c + j, k);
      }
    }
    if (take() != ')') {
      throw std::invalid_argument("missing closure");
    }
  };
  fill(fill, 0, 0, side);
  if (pos != code.size()) {
    throw std::invalid_argument("trailing input");
  }
  return g;
}
} // namespace eez::daily::board
