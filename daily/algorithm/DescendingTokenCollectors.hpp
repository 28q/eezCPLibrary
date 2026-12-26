// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingTokenCollectors.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingTokenCollectors.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct DescendingCollection {
  int count;
  std::array<int, 3> columns;
};
inline DescendingCollection descending_token_collectors(const Bits &a, int radius) {
  auto [h, w] = detail::bits(a);
  if (w < 3 || w > 20 || h > 20 || radius < 0) {
    throw std::invalid_argument("board or radius");
  }
  DescendingCollection best{-1, {}};
  for (int x = 0; x < w; ++x) {
    for (int y = x + 1; y < w; ++y) {
      for (int z = y + 1; z < w; ++z) {
        std::array cols{x, y, z};
        auto cur = a;
        int score = 0;
        for (int line = h; line > 0; --line) {
          std::array<int, 3> hits{-1, -1, -1};
          for (int j = 0; j < 3; ++j) {
            int shortest = std::numeric_limits<int>::max();
            for (int c = 0; c < w; ++c) {
              for (int r = line - 1; r >= 0; --r) {
                if (cur[r][c] == '1') {
                  int d = line - r + std::abs(cols[j] - c);
                  if (d <= radius && d < shortest) {
                    shortest = d;
                    hits[j] = r * w + c;
                  }
                }
              }
            }
          }
          for (int i : hits) {
            if (i >= 0 && cur[i / w][i % w] == '1') {
              cur[i / w][i % w] = '0';
              ++score;
            }
          }
        }
        if (score > best.count) {
          best = {score, cols};
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
