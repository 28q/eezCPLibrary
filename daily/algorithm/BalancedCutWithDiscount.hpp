// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedCutWithDiscount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedCutWithDiscount.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DiscountCut {
  bool horizontal;
  int boundary;
  std::optional<Cell> discount;
};
inline std::optional<DiscountCut> balanced_cut_with_discount(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  std::int64_t total = 0;
  for (auto const &row : a) {
    for (int x : row) {
      if (x <= 0) {
        throw std::invalid_argument("positive entries");
      }
      total += x;
    }
  }
  for (int transpose = 0; transpose < 2; ++transpose) {
    int H = transpose ? w : h, W = transpose ? h : w;
    if (H < 2 || !W) {
      continue;
    }
    auto pos = [&](int r, int c) { return transpose ? Cell{c, r} : Cell{r, c}; };
    auto val = [&](int r, int c) {
      auto p = pos(r, c);
      return a[p.r][p.c];
    };
    std::map<std::int64_t, std::pair<Cell, Cell>> bounds;
    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        auto p = Cell{r, c};
        auto [it, added] = bounds.try_emplace(val(r, c), p, p);
        (void)added;
        it->second.second = p;
      }
    }
    std::int64_t front = 0;
    for (int cut = 1; cut < H; ++cut) {
      for (int c = 0; c < W; ++c) {
        front += val(cut - 1, c);
      }
      auto rest = total - front;
      if (rest == front) {
        return DiscountCut{!transpose, cut, std::nullopt};
      }
      bool upper = front > rest;
      int low = upper ? 0 : cut, high = upper ? cut : H;
      auto diff = std::abs(front - rest);
      if (std::int64_t(high - low) * W <= 1) {
        continue;
      }
      auto it = bounds.find(diff);
      if (it == bounds.end()) {
        continue;
      }
      if (high - low == 1 || W == 1) {
        for (auto q : {Cell{low, 0}, Cell{high - 1, W - 1}}) {
          if (val(q.r, q.c) == diff) {
            return DiscountCut{!transpose, cut, pos(q.r, q.c)};
          }
        }
      } else {
        auto q = upper ? it->second.first : it->second.second;
        if (q.r >= low && q.r < high) {
          return DiscountCut{!transpose, cut, pos(q.r, q.c)};
        }
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
