// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingSquareCarpets.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingSquareCarpets.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <bitset>

namespace eez::daily::board {
struct FloorCarpet {
  Cell corner;
  int side;
};
inline std::vector<FloorCarpet> overlapping_square_carpets(const Bits &a) {
  auto [h, w] = detail::bits(a);
  if (h > 10 || w > 10) {
    throw std::length_error("10x10");
  }
  using M = std::bitset<100>;
  int n = h * w;
  M need;
  std::vector<std::pair<FloorCarpet, M>> all;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '1') {
        need.set(r * w + c);
      }
      M mask;
      for (int s = 1; r + s <= h && c + s <= w; ++s) {
        bool valid = true;
        for (int k = 0; k < s; ++k) {
          int t = r + s - 1, v = c + s - 1;
          if (a[t][c + k] == '0' || a[r + k][v] == '0') {
            valid = false;
          }
          mask.set(t * w + c + k);
          mask.set((r + k) * w + v);
        }
        if (!valid) {
          break;
        }
        if (!all.empty() && all.back().first.corner == Cell{r, c}) {
          all.pop_back();
        }
        all.push_back({{{r, c}, s}, mask});
      }
    }
  }
  std::sort(all.begin(), all.end(), [](auto &l, auto &r) { return l.first.side > r.first.side; });
  std::vector<M> cover;
  std::vector<FloorCarpet> tiles;
  for (auto &[sq, m] : all) {
    bool sub = false;
    for (auto z : cover) {
      if ((m & ~z).none()) {
        sub = true;
      }
    }
    if (!sub) {
      cover.push_back(m);
      tiles.push_back(sq);
    }
  }
  int C = int(cover.size());
  std::vector<std::vector<int>> options(n);
  std::vector<M> joint(n);
  for (int i = 0; i < C; ++i) {
    for (int p = 0; p < n; ++p) {
      if (cover[i][p]) {
        joint[p] |= cover[i];
        options[p].push_back(i);
      }
    }
  }
  std::vector<int> ans, cur;
  M rem = need;
  while (rem.any()) {
    int best = 0;
    for (int i = 1; i < C; ++i) {
      if ((rem & cover[i]).count() > (rem & cover[best]).count()) {
        best = i;
      }
    }
    ans.push_back(best);
    rem &= ~cover[best];
  }
  auto rec = [&](auto &&self, M left) -> void {
    if (left.none()) {
      if (cur.size() < ans.size()) {
        ans = cur;
      }
      return;
    }
    int pick = -1, lb = 0;
    M free = left;
    for (int q = 0; q < n; ++q) {
      if (left[q]) {
        if (free[q]) {
          ++lb;
          free &= ~joint[q];
        }
        if (pick < 0 || options[q].size() < options[pick].size()) {
          pick = q;
        }
      }
    }
    if (cur.size() + std::size_t(lb) >= ans.size()) {
      return;
    }
    for (int i : options[pick]) {
      cur.push_back(i);
      self(self, left & ~cover[i]);
      cur.pop_back();
    }
  };
  rec(rec, need);
  std::vector<FloorCarpet> out;
  for (int i : ans) {
    out.push_back(tiles[i]);
  }
  return out;
}
} // namespace eez::daily::board
