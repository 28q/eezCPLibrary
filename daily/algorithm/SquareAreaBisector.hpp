// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareAreaBisector.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareAreaBisector.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct SquareAreaLevel {
  std::int64_t base_y, numerator, denominator;
};
inline std::optional<SquareAreaLevel>
square_area_bisector(const std::vector<std::array<int, 3>> &squares, bool union_only = true) {
  if (squares.empty()) {
    return {};
  }
  if (squares.size() > 200000) {
    throw std::length_error("squares");
  }
  using I = std::int64_t;
  struct Event {
    int y, x, r, d;
  };
  struct Band {
    int lo, hi;
    I width;
  };
  std::vector<int> xs;
  std::vector<Event> ev;
  for (auto [x, y, l] : squares) {
    if (x < 0 || y < 0 || x > 1000000000 || y > 1000000000 || l <= 0 || l > 1000000000) {
      throw std::invalid_argument("square");
    }
    xs.push_back(x);
    xs.push_back(x + l);
    ev.push_back({y, x, x + l, 1});
    ev.push_back({y + l, x, x + l, -1});
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  std::sort(ev.begin(), ev.end(), [](auto a, auto b) { return a.y < b.y; });
  std::vector<int> cnt(xs.size() * 4);
  std::vector<I> covered(xs.size() * 4);
  auto update = [&](auto &&self, int p, int l, int r, int a, int b, int d) -> void {
    if (b <= l || r <= a) {
      return;
    }
    if (a <= l && r <= b) {
      cnt[p] += d;
    } else {
      int m = (l + r) / 2;
      self(self, 2 * p, l, m, a, b, d);
      self(self, 2 * p + 1, m, r, a, b, d);
    }
    covered[p] = cnt[p] ? I(xs[r]) - xs[l] : (r - l == 1 ? 0 : covered[2 * p] + covered[2 * p + 1]);
  };
  std::vector<Band> bands;
  I total = 0, width = 0;
  int prev = ev[0].y;
  for (std::size_t i = 0; i < ev.size();) {
    int y = ev[i].y;
    if (prev < y && width) {
      if (width > (INT64_MAX - total) / (y - prev)) {
        throw std::overflow_error("square area");
      }
      total += width * (y - prev);
      bands.push_back({prev, y, width});
    }
    do {
      auto e = ev[i++];
      if (union_only) {
        int l = std::lower_bound(xs.begin(), xs.end(), e.x) - xs.begin(),
            r = std::lower_bound(xs.begin(), xs.end(), e.r) - xs.begin();
        update(update, 1, 0, int(xs.size()) - 1, l, r, e.d);
        width = covered[1];
      } else {
        width += I(e.d) * (e.r - e.x);
      }
    } while (i < ev.size() && ev[i].y == y);
    prev = y;
  }
  I sofar = 0, half = total / 2 + total % 2;
  for (auto b : bands) {
    I v = b.width * (b.hi - b.lo);
    if (v >= half - sofar) {
      return SquareAreaLevel{b.lo, total - 2 * sofar, 2 * b.width};
    }
    sofar += v;
  }
  throw std::logic_error("no area");
}
} // namespace eez::daily::board
