// https://28q.github.io/eezCPLibrary/daily/algorithm/ChosenClusterGravity.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChosenClusterGravity.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ChosenClusterResult {
  Bits board;
  std::vector<int> removed;
};
inline ChosenClusterResult chosen_cluster_gravity(Bits a, const std::vector<Cell> &moves) {
  auto [h, w] = detail::shape(a);
  std::vector<int> cnt;
  for (auto s : moves) {
    cnt.push_back(0);
    if (s.r < 0 || s.c < 0 || s.r >= h || s.c >= w || a[s.r][s.c] == '.') {
      continue;
    }
    char color = a[s.r][s.c];
    std::vector<int> q{s.r * w + s.c};
    std::vector<bool> seen(h * w);
    seen[q[0]] = true;
    for (std::size_t i = 0; i < q.size(); ++i) {
      for (int d = 0; d < 4; ++d) {
        int r = q[i] / w + detail::dr[d], c = q[i] % w + detail::dc[d];
        if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == color && !seen[r * w + c]) {
          seen[r * w + c] = true;
          q.push_back(r * w + c);
        }
      }
    }
    if (q.size() < 2) {
      continue;
    }
    cnt.back() = q.size();
    for (int p : q) {
      a[p / w][p % w] = '.';
    }
    Bits b(h, std::string(w, '.'));
    int dest = 0;
    for (int c = 0; c < w; ++c) {
      int pos = h;
      for (int r = h - 1; r >= 0; --r) {
        if (a[r][c] != '.') {
          b[--pos][dest] = a[r][c];
        }
      }
      if (pos < h) {
        ++dest;
      }
    }
    a.swap(b);
  }
  return {std::move(a), std::move(cnt)};
}
} // namespace eez::daily::board
