// https://28q.github.io/eezCPLibrary/daily/algorithm/RoutedBorderHerd.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoutedBorderHerd.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class RoutedBorderHerd {
  Bits a;
  int h, w;
  std::vector<int> right, bottom, count;
  std::int64_t bill = 0;
  int trace(int r, int c, int delta) {
    while (r < h && c < w) {
      count[r * w + c] += delta;
      if (a[r][c] == 'R') {
        ++c;
      } else {
        ++r;
      }
    }
    return c == w ? right[r] : bottom[c];
  }

public:
  RoutedBorderHerd(Bits directions, std::vector<int> row_exit, std::vector<int> col_exit)
      : a(std::move(directions)), right(std::move(row_exit)), bottom(std::move(col_exit)) {
    auto sh = detail::shape(a);
    h = sh.h;
    w = sh.w;
    if (!h || !w || right.size() != static_cast<std::size_t>(h) ||
        bottom.size() != static_cast<std::size_t>(w)) {
      throw std::invalid_argument("exit counts");
    }
    for (int v : right) {
      if (v < 0) {
        throw std::invalid_argument("fee");
      }
    }
    for (int v : bottom) {
      if (v < 0) {
        throw std::invalid_argument("fee");
      }
    }
    count.assign(h * w, 1);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int i = r * w + c;
        bool east = a[r][c] == 'R';
        if (!east && a[r][c] != 'D') {
          throw std::invalid_argument("arrow");
        }
        if (east && c + 1 < w) {
          count[i + 1] += count[i];
        } else if (!east && r + 1 < h) {
          count[i + w] += count[i];
        } else {
          bill += std::int64_t(count[i]) * (east ? right[r] : bottom[c]);
        }
      }
    }
  }
  std::int64_t total() const { return bill; }
  std::int64_t flip(Cell x) {
    auto [r, c] = x;
    if (r < 0 || r >= h || c < 0 || c >= w) {
      throw std::out_of_range("cell");
    }
    int n = count[r * w + c];
    bool e = a[r][c] == 'R';
    int old = trace(r + !e, c + e, -n);
    a[r][c] = e ? 'D' : 'R';
    int now = trace(r + e, c + !e, n);
    bill += std::int64_t(n) * (now - old);
    return bill;
  }
};
} // namespace eez::daily::board
