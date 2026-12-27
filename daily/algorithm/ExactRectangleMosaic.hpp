// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactRectangleMosaic.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactRectangleMosaic.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct MosaicRect {
  int x0, y0, x1, y1;
};
struct RectangleMosaicAudit {
  bool perfect;
  MosaicRect region;
  int multiplicity;
};
inline RectangleMosaicAudit exact_rectangle_mosaic(const std::vector<MosaicRect> &a) {
  if (a.empty()) {
    throw std::invalid_argument("empty");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 16)) {
    throw std::length_error("size");
  }
  std::vector<std::array<int, 4>> e;
  std::vector<int> ys;
  for (auto p : a) {
    if (p.x0 >= p.x1 || p.y0 >= p.y1) {
      throw std::invalid_argument("invalid rectangle");
    }
    e.push_back({p.x0, p.y0, p.y1, 1});
    e.push_back({p.x1, p.y0, p.y1, -1});
    ys.push_back(p.y0);
    ys.push_back(p.y1);
  }
  std::sort(e.begin(), e.end());
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  int n = ys.size() - 1;
  std::vector<int> lo(4 * n + 4), hi(lo), tag(lo);
  auto id = [&](int y) { return int(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
  auto upd = [&](auto &&self, int k, int l, int r, int u, int v, int d) -> void {
    if (v <= l || r <= u) {
      return;
    }
    if (u <= l && r <= v) {
      tag[k] += d;
      lo[k] += d;
      hi[k] += d;
      return;
    }
    int m = (l + r) / 2;
    self(self, 2 * k, l, m, u, v, d);
    self(self, 2 * k + 1, m, r, u, v, d);
    lo[k] = tag[k] + std::min(lo[k * 2], lo[k * 2 + 1]);
    hi[k] = tag[k] + std::max(hi[k * 2], hi[k * 2 + 1]);
  };
  for (std::size_t i = 0; i < e.size();) {
    int x = e[i][0];
    do {
      auto v = e[i++];
      upd(upd, 1, 0, n, id(v[1]), id(v[2]), v[3]);
    } while (i < e.size() && e[i][0] == x);
    if (i == e.size()) {
      break;
    }
    if (lo[1] != 1 || hi[1] != 1) {
      int k = 1, l = 0, r = n, base = 0;
      while (r - l > 1) {
        int m = (l + r) / 2;
        base += tag[k];
        k *= 2;
        if (base + lo[k] != 1 || base + hi[k] != 1) {
          r = m;
        } else {
          ++k;
          l = m;
        }
      }
      return {false, {x, ys[l], e[i][0], ys[r]}, base + lo[k]};
    }
  }
  return {true, {e.front()[0], ys.front(), e.back()[0], ys.back()}, 1};
}
} // namespace eez::daily::board
