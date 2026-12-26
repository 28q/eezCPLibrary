// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximalTwoColorPatches.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximalTwoColorPatches.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::vector<std::array<int, 4>> maximal_two_color_patches(const Bits &a) {
  auto [h, w] = detail::shape(a);
  if (h > 20 || w > 20) {
    throw std::length_error("side > 20");
  }
  std::vector<unsigned char> covered(h * h * w * w), seen(h * w);
  std::vector<int> q;
  std::vector<std::array<int, 4>> out;
  auto id = [&](int t, int l, int b, int r) { return ((t * w + l) * h + b) * w + r; };
  for (int dh = h; dh > 0; --dh) {
    for (int dw = w; dw > 0; --dw) {
      for (int t = 0; t + dh <= h; ++t) {
        for (int l = 0; l + dw <= w; ++l) {
          int b = t + dh - 1, r = l + dw - 1;
          bool found = covered[id(t, l, b, r)];
          if (!found) {
            std::fill(seen.begin(), seen.end(), 0);
            std::array<int, 256> cnt{};
            int colors = 0, multi = 0;
            for (int u = t; u <= b && colors <= 2; ++u) {
              for (int v = l; v <= r && colors <= 2; ++v) {
                int s = u * w + v;
                if (seen[s]) {
                  continue;
                }
                char x = a[u][v];
                int f = ++cnt[static_cast<unsigned char>(x)];
                if (f == 1) {
                  ++colors;
                }
                if (f == 2) {
                  ++multi;
                }
                seen[s] = 1;
                q.assign(1, s);
                for (std::size_t z = 0; z < q.size(); ++z) {
                  int i = q[z];
                  for (int k = 0; k < 4; ++k) {
                    int y = i / w + detail::dr[k], c = i % w + detail::dc[k];
                    if (t <= y && y <= b && l <= c && c <= r && !seen[y * w + c] && a[y][c] == x) {
                      seen[y * w + c] = 1;
                      q.push_back(y * w + c);
                    }
                  }
                }
              }
            }
            found = colors == 2 && multi == 1;
            if (found) {
              out.push_back({t, l, b + 1, r + 1});
            }
          }
          if (found) {
            if (dh > 1) {
              covered[id(t + 1, l, b, r)] = 1;
              covered[id(t, l, b - 1, r)] = 1;
            }
            if (dw > 1) {
              covered[id(t, l + 1, b, r)] = 1;
              covered[id(t, l, b, r - 1)] = 1;
            }
          }
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
