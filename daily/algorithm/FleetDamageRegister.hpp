// https://28q.github.io/eezCPLibrary/daily/algorithm/FleetDamageRegister.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FleetDamageRegister.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class FleetDamageRegister {
  Bits a;
  int h, w, alive = 0;
  std::vector<int> id, left;

public:
  explicit FleetDamageRegister(Bits b) : a(std::move(b)) {
    auto s = detail::shape(a);
    h = s.h;
    w = s.w;
    id.assign(h * w, -1);
    for (auto &r : a) {
      for (auto x : r) {
        if (x != '.' && x != 'x' && x != '@') {
          throw std::invalid_argument("ship");
        }
      }
    }
    for (int p = 0; p < h * w; ++p) {
      if (id[p] < 0 && a[p / w][p % w] != '.') {
        int k = left.size();
        left.push_back(0);
        std::vector<int> q{p};
        id[p] = k;
        for (std::size_t i = 0; i < q.size(); ++i) {
          int u = q[i];
          left[k] += a[u / w][u % w] == 'x';
          for (int d = 0; d < 4; ++d) {
            int r = u / w + detail::dr[d], c = u % w + detail::dc[d];
            if (r >= 0 && r < h && c >= 0 && c < w && id[r * w + c] < 0 && a[r][c] != '.') {
              id[r * w + c] = k;
              q.push_back(r * w + c);
            }
          }
        }
        alive += left[k] > 0;
      }
    }
  }
  int afloat() const { return alive; }
  bool hit(Cell p) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::out_of_range("cell");
    }
    if (a[p.r][p.c] != 'x') {
      return false;
    }
    a[p.r][p.c] = '@';
    if (--left[id[p.r * w + p.c]] == 0) {
      --alive;
      return true;
    }
    return false;
  }
};
} // namespace eez::daily::board
