// https://28q.github.io/eezCPLibrary/daily/algorithm/MazeDiameterWitness.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MazeDiameterWitness.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MazeDiameterWitness {
  int length;
  Cell a, b;
};
inline std::optional<MazeDiameterWitness> maze_diameter_witness(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int n = h * w;
  std::vector<int> stamp(n, -1), dist(n), q;
  std::optional<MazeDiameterWitness> best;
  for (int s = 0; s < n; ++s) {
    if (a[s / w][s % w] == '1') {
      continue;
    }
    stamp[s] = s;
    dist[s] = 0;
    q.assign(1, s);
    for (std::size_t k = 0; k < q.size(); ++k) {
      int i = q[k];
      if (!best || dist[i] > best->length) {
        best = MazeDiameterWitness{dist[i], {s / w, s % w}, {i / w, i % w}};
      }
      for (int d = 0; d < 4; ++d) {
        int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
        if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '0' && stamp[r * w + c] != s) {
          int j = r * w + c;
          stamp[j] = s;
          dist[j] = dist[i] + 1;
          q.push_back(j);
        }
      }
    }
  }
  return best;
}
} // namespace eez::daily::board
