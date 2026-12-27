// https://28q.github.io/eezCPLibrary/daily/algorithm/MaskingTapeRegions.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaskingTapeRegions.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::vector<std::int64_t> masking_tape_regions(int w, int h,
                                                      const std::vector<std::array<int, 4>> &rs) {
  if (w < 0 || h < 0 || rs.size() > 2000000) {
    throw std::invalid_argument("dimensions or rectangle count");
  }
  std::vector<int> xs{0, w}, ys{0, h};
  for (auto [x, y, X, Y] : rs) {
    if (x < 0 || y < 0 || X > w || Y > h || x >= X || y >= Y) {
      throw std::invalid_argument("tape rectangle");
    }
    xs.push_back(x);
    xs.push_back(X);
    ys.push_back(y);
    ys.push_back(Y);
  }
  for (auto *p : {&xs, &ys}) {
    std::sort(p->begin(), p->end());
    p->erase(std::unique(p->begin(), p->end()), p->end());
  }
  int W = xs.size(), H = ys.size();
  if (std::int64_t(W) * H > 8000000) {
    throw std::length_error("compressed grid");
  }
  std::vector<int> a(W * H);
  auto index = [](const auto &v, int x) {
    return int(std::lower_bound(v.begin(), v.end(), x) - v.begin());
  };
  for (auto [x, y, X, Y] : rs) {
    int l = index(xs, x), r = index(xs, X), u = index(ys, y), d = index(ys, Y);
    ++a[u * W + l];
    --a[d * W + l];
    --a[u * W + r];
    ++a[d * W + r];
  }
  for (int r = 0; r < H; ++r) {
    for (int c = 1; c < W; ++c) {
      a[r * W + c] += a[r * W + c - 1];
    }
  }
  for (int r = 1; r < H; ++r) {
    for (int c = 0; c < W; ++c) {
      a[r * W + c] += a[(r - 1) * W + c];
    }
  }
  std::vector<std::int64_t> areas;
  std::vector<int> q;
  for (int r = 0; r + 1 < H; ++r) {
    for (int c = 0; c + 1 < W; ++c) {
      if (!a[r * W + c]) {
        a[r * W + c] = -1;
        q.assign(1, r * W + c);
        std::int64_t area = 0;
        for (std::size_t t = 0; t < q.size(); ++t) {
          int i = q[t], y = i / W, x = i % W;
          area += std::int64_t(ys[y + 1] - ys[y]) * (xs[x + 1] - xs[x]);
          for (int k = 0; k < 4; ++k) {
            int yy = y + detail::dr[k], xx = x + detail::dc[k];
            if (yy >= 0 && yy + 1 < H && xx >= 0 && xx + 1 < W && !a[yy * W + xx]) {
              a[yy * W + xx] = -1;
              q.push_back(yy * W + xx);
            }
          }
        }
        areas.push_back(area);
      }
    }
  }
  std::sort(areas.begin(), areas.end());
  return areas;
}
} // namespace eez::daily::board
