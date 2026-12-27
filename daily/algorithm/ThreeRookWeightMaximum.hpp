// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRookWeightMaximum.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRookWeightMaximum.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct ThreeRooks {
  std::int64_t score;
  std::array<Cell, 3> cells;
};
inline std::optional<ThreeRooks> three_rook_weight_maximum(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  if (h < 3 || w < 3) {
    return {};
  }
  using Opt = std::array<std::optional<Cell>, 3>;
  auto add = [&](Opt &x, Cell p) {
    for (auto &v : x) {
      if (v && v->c == p.c) {
        if (a[v->r][v->c] >= a[p.r][p.c]) {
          return;
        }
        v.reset();
        break;
      }
    }
    std::array<std::optional<Cell>, 4> vals{x[0], x[1], x[2], p};
    std::sort(vals.begin(), vals.end(), [&](auto l, auto r) {
      if (!r) {
        return bool(l);
      }
      if (!l) {
        return false;
      }
      return a[l->r][l->c] > a[r->r][r->c];
    });
    std::copy_n(vals.begin(), 3, x.begin());
  };
  std::vector<Opt> suffix(h + 1);
  for (int r = h - 1; r >= 0; --r) {
    suffix[r] = suffix[r + 1];
    for (int c = 0; c < w; ++c) {
      add(suffix[r], {r, c});
    }
  }
  Opt pre{};
  ThreeRooks best{INT64_MIN, {}};
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      for (auto p : pre) {
        if (p && p->c != c) {
          for (auto q : suffix[r + 1]) {
            if (q && q->c != p->c && q->c != c) {
              auto v = std::int64_t(a[p->r][p->c]) + a[r][c] + a[q->r][q->c];
              if (v > best.score) {
                best = {v, {*p, {r, c}, *q}};
              }
            }
          }
        }
      }
    }
    for (int c = 0; c < w; ++c) {
      add(pre, {r, c});
    }
  }
  return best;
}
} // namespace eez::daily::board
