// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleWallOpeningSizes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleWallOpeningSizes.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline Matrix single_wall_opening_sizes(const Bits &g) {
  auto [h, w] = detail::bits(g);
  int n = h * w;
  std::vector<int> id(n, -1), sizes;
  auto each = [&](int v, auto cb) {
    for (int d = 0; d < 4; ++d) {
      int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
      if (r >= 0 && r < h && c >= 0 && c < w) {
        cb(r * w + c);
      }
    }
  };
  for (int s = 0; s < n; ++s) {
    if (id[s] >= 0 || g[s / w][s % w] == '1') {
      continue;
    }
    int i = static_cast<int>(sizes.size());
    std::vector<int> q{s};
    id[s] = i;
    for (std::size_t t = 0; t < q.size(); ++t) {
      each(q[t], [&](int u) {
        if (id[u] < 0 && g[u / w][u % w] == '0') {
          id[u] = i;
          q.push_back(u);
        }
      });
    }
    sizes.push_back(static_cast<int>(q.size()));
  }
  Matrix ans(h, std::vector<std::int32_t>(w));
  for (int v = 0; v < n; ++v) {
    if (id[v] >= 0) {
      continue;
    }
    std::array<int, 4> neighbor{};
    int count = 0, sum = 1;
    each(v, [&](int u) {
      int x = id[u];
      if (x >= 0 &&
          std::find(neighbor.begin(), neighbor.begin() + count, x) == neighbor.begin() + count) {
        neighbor[count++] = x;
        sum += sizes[x];
      }
    });
    ans[v / w][v % w] = sum;
  }
  return ans;
}
} // namespace eez::daily::board
