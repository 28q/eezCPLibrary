// https://28q.github.io/eezCPLibrary/daily/algorithm/PlusSilhouetteCover.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlusSilhouetteCover.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct PlusSilhouetteStamp {
  Cell center;
  int radius;
};
inline std::optional<std::vector<PlusSilhouetteStamp>> plus_silhouette_cover(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int n = h * w;
  std::vector<int> reach(n), v(w);
  for (int r = 0; r < h; ++r) {
    int hor = 0;
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '0') {
        hor = v[c] = 0;
      } else {
        ++hor;
        ++v[c];
      }
      reach[r * w + c] = std::min(hor, v[c]);
    }
  }
  std::fill(v.begin(), v.end(), 0);
  std::vector<int> dx(n), dy(n);
  std::vector<PlusSilhouetteStamp> out;
  for (int r = h - 1; r >= 0; --r) {
    int hor = 0;
    for (int c = w - 1; c >= 0; --c) {
      if (a[r][c] == '0') {
        hor = v[c] = 0;
      } else {
        ++hor;
        ++v[c];
      }
      int d = std::min({hor, v[c], reach[r * w + c]}) - 1;
      if (d > 0) {
        out.push_back({{r, c}, d});
        ++dx[r * w + c - d];
        if (c + d + 1 < w) {
          --dx[r * w + c + d + 1];
        }
        ++dy[(r - d) * w + c];
        if (r + d + 1 < h) {
          --dy[(r + d + 1) * w + c];
        }
      }
    }
  }
  for (int i = 0; i < n; ++i) {
    if (i % w) {
      dx[i] += dx[i - 1];
    }
    if (i >= w) {
      dy[i] += dy[i - w];
    }
    if ((dx[i] > 0 || dy[i] > 0) != (a[i / w][i % w] == '1')) {
      return std::nullopt;
    }
  }
  return out;
}
} // namespace eez::daily::board
