// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedFilledTriangles.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedFilledTriangles.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int stacked_filled_triangles(const Bits &a, int k) {
  auto [h, w] = detail::bits(a);
  if (k < 1 || h > 100 || w > 100) {
    throw std::invalid_argument("triangle stack");
  }
  if (k > h || !h || !w) {
    return 0;
  }
  std::vector<int> height(h * w), prev(h * w), next(h * w);
  for (int i = h * w - 1; i >= 0; --i) {
    if (a[i / w][i % w] == '1') {
      int r = i / w, c = i % w;
      height[i] = 1 + (r + 1 < h && c && c + 1 < w
                           ? std::min({height[i + w - 1], height[i + w], height[i + w + 1]})
                           : 0);
      prev[i] = height[i] * height[i];
    }
  }
  for (int t = 2; t <= k; ++t) {
    int levels = std::bit_width(unsigned(w));
    std::vector<std::vector<int>> rmq(levels, prev);
    for (int j = 1; j < levels; ++j) {
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c + (1 << j) <= w; ++c) {
          rmq[j][r * w + c] =
              std::max(rmq[j - 1][r * w + c], rmq[j - 1][r * w + c + (1 << (j - 1))]);
        }
      }
    }
    std::fill(next.begin(), next.end(), 0);
    for (int i = 0; i < h * w; ++i) {
      int r = i / w, c = i % w;
      for (int d = 1; d <= height[i] && r + d < h; ++d) {
        int l = c - d + 1, v = c + d - 1, j = std::bit_width(unsigned(v - l + 1)) - 1,
            base = (r + d) * w;
        int best = std::max(rmq[j][base + l], rmq[j][base + v - (1 << j) + 1]);
        if (best) {
          next[i] = std::max(next[i], d * d + best);
        }
      }
    }
    prev.swap(next);
  }
  return *std::max_element(prev.begin(), prev.end());
}
} // namespace eez::daily::board
