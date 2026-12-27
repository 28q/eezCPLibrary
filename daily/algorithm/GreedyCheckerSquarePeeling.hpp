// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCheckerSquarePeeling.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCheckerSquarePeeling.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PeeledCheckerSquare {
  Cell first;
  int size;
};
inline std::vector<PeeledCheckerSquare> greedy_checker_square_peeling(const Bits &a) {
  auto [h, w] = detail::bits(a);
  std::vector<int> size(h * w);
  std::priority_queue<std::pair<int, int>> heap;
  for (int i = h * w - 1; i >= 0; --i) {
    int r = i / w, c = i % w;
    size[i] = 1;
    if (r + 1 < h && c + 1 < w && a[r][c] != a[r + 1][c] && a[r][c] != a[r][c + 1] &&
        a[r][c] == a[r + 1][c + 1]) {
      size[i] += std::min({size[i + w], size[i + 1], size[i + w + 1]});
    }
    heap.emplace(size[i], -i);
  }
  std::vector<PeeledCheckerSquare> out;
  while (!heap.empty()) {
    auto [d, neg] = heap.top();
    heap.pop();
    int i = -neg;
    if (d != size[i]) {
      continue;
    }
    int r = i / w, c = i % w;
    out.push_back({{r, c}, d});
    for (int y = std::max(0, r - d + 1); y < r + d; ++y) {
      for (int x = std::max(0, c - d + 1); x < c + d; ++x) {
        int j = y * w + x, k = std::max({0, r - y, c - x});
        if (k < size[j]) {
          size[j] = k;
          if (k) {
            heap.emplace(k, -j);
          }
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
