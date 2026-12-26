// https://28q.github.io/eezCPLibrary/daily/algorithm/VacantRectangleSizeInventory.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VacantRectangleSizeInventory.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::vector<std::int64_t>> vacant_rectangle_size_inventory(const Bits &g) {
  auto [h, w] = detail::bits(g);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  std::vector<std::vector<std::int64_t>> out(h, std::vector<std::int64_t>(w));
  std::vector<int> height(w), prev(w), stack;
  stack.reserve(w);
  for (auto &row : g) {
    for (int j = 0; j < w; ++j) {
      height[j] = row[j] == '0' ? height[j] + 1 : 0;
    }
    stack.clear();
    for (int j = 0; j < w; ++j) {
      while (!stack.empty() && height[stack.back()] >= height[j]) {
        stack.pop_back();
      }
      prev[j] = stack.empty() ? -1 : stack.back();
      stack.push_back(j);
    }
    stack.clear();
    for (int j = w - 1; j >= 0; --j) {
      while (!stack.empty() && height[stack.back()] > height[j]) {
        stack.pop_back();
      }
      int end = stack.empty() ? w : stack.back();
      stack.push_back(j);
      if (!height[j]) {
        continue;
      }
      int a = j - prev[j], b = end - j;
      auto &diff = out[height[j] - 1];
      ++diff[0];
      if (a < w) {
        --diff[a];
      }
      if (b < w) {
        --diff[b];
      }
      if (std::int64_t(a) + b < w) {
        ++diff[a + b];
      }
    }
  }
  for (int i = 0; i < h; ++i) {
    std::int64_t delta = 0, total = 0;
    for (auto &x : out[i]) {
      delta += x;
      total += delta;
      x = total;
    }
  }
  for (int i = h - 2; i >= 0; --i) {
    for (int j = 0; j < w; ++j) {
      out[i][j] += out[i + 1][j];
    }
  }
  return out;
}
} // namespace eez::daily::board
