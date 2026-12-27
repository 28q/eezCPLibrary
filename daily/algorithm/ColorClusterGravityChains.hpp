// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorClusterGravityChains.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorClusterGravityChains.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<int, Bits> color_cluster_gravity_chains(Bits a, int threshold = 4) {
  auto [h, w] = detail::shape(a);
  if (threshold <= 0) {
    throw std::invalid_argument("threshold");
  }
  int n = h * w, rounds = 0;
  while (true) {
    std::vector<unsigned char> seen(n);
    std::vector<int> erase, q;
    for (int i = 0; i < n; ++i) {
      if (a[i / w][i % w] != '.' && !seen[i]) {
        seen[i] = 1;
        q.assign(1, i);
        char x = a[i / w][i % w];
        for (std::size_t j = 0; j < q.size(); ++j) {
          int v = q[j];
          for (int k = 0; k < 4; ++k) {
            int r = v / w + detail::dr[k], c = v % w + detail::dc[k];
            if (r >= 0 && r < h && c >= 0 && c < w && !seen[r * w + c] && a[r][c] == x) {
              seen[r * w + c] = 1;
              q.push_back(r * w + c);
            }
          }
        }
        if (static_cast<int>(q.size()) >= threshold) {
          erase.insert(erase.end(), q.begin(), q.end());
        }
      }
    }
    if (erase.empty()) {
      break;
    }
    ++rounds;
    for (int j : erase) {
      a[j / w][j % w] = '.';
    }
    for (int c = 0; c < w; ++c) {
      int p = h;
      for (int r = h - 1; r >= 0; --r) {
        if (a[r][c] != '.') {
          a[--p][c] = a[r][c];
        }
      }
      while (p > 0) {
        a[--p][c] = '.';
      }
    }
  }
  return {rounds, std::move(a)};
}
} // namespace eez::daily::board
