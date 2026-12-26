// https://28q.github.io/eezCPLibrary/daily/algorithm/IceBlockFirestorm.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IceBlockFirestorm.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FirestormResult {
  Matrix board;
  std::int64_t total;
  int largest;
};
inline FirestormResult ice_block_firestorm(Matrix a, const std::vector<int> &levels) {
  auto [h, w] = detail::shape(a);
  if (!h || h != w || !std::has_single_bit(static_cast<unsigned>(h))) {
    throw std::invalid_argument("power-of-two square");
  }
  for (auto &row : a) {
    for (auto x : row) {
      if (x < 0) {
        throw std::invalid_argument("ice");
      }
    }
  }
  auto neighbors = [&](int r, int c, auto op) {
    for (int d = 0; d < 4; ++d) {
      int i = r + detail::dr[d], j = c + detail::dc[d];
      if (i >= 0 && i < h && j >= 0 && j < w) {
        op(i, j);
      }
    }
  };
  for (int level : levels) {
    if (level < 0 || level >= static_cast<int>(std::bit_width(static_cast<unsigned>(h)))) {
      throw std::invalid_argument("level");
    }
    int side = 1 << level;
    Matrix next(h, std::vector<std::int32_t>(w));
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        int y = i / side * side, x = j / side * side;
        next[y + (j - x)][x + side - 1 - (i - y)] = a[i][j];
      }
    }
    std::vector<Cell> less;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (next[i][j]) {
          int cnt = 0;
          neighbors(i, j, [&](int r, int c) { cnt += next[r][c] > 0; });
          if (cnt < 3) {
            less.push_back({i, j});
          }
        }
      }
    }
    for (auto [r, c] : less) {
      --next[r][c];
    }
    a = std::move(next);
  }
  std::int64_t total = 0;
  int largest = 0;
  std::vector<char> seen(h * w);
  for (int v = 0; v < h * w; ++v) {
    total += a[v / w][v % w];
    if (seen[v] || !a[v / w][v % w]) {
      continue;
    }
    std::vector<int> group{v};
    seen[v] = 1;
    for (std::size_t j = 0; j < group.size(); ++j) {
      neighbors(group[j] / w, group[j] % w, [&](int i, int c) {
        if (a[i][c] && !seen[i * w + c]) {
          seen[i * w + c] = 1;
          group.push_back(i * w + c);
        }
      });
    }
    largest = std::max(largest, static_cast<int>(group.size()));
  }
  return {std::move(a), total, largest};
}
} // namespace eez::daily::board
