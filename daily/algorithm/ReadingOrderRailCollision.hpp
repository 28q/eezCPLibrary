// https://28q.github.io/eezCPLibrary/daily/algorithm/ReadingOrderRailCollision.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReadingOrderRailCollision.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
namespace eez::daily::board {
struct RailCrash {
  Cell at;
  std::uint64_t tick;
};
inline std::optional<RailCrash> reading_order_rail_collision(std::vector<std::string> a,
                                                             std::uint64_t limit) {
  auto [h, w] = detail::shape(a);
  struct Cart {
    int r, c, d, t;
  };
  std::vector<Cart> carts;
  std::vector<int> occ(h * w, -1), order;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char ch = a[r][c];
      auto f = std::string_view("^>v<").find(ch);
      if (f != std::string_view::npos) {
        int i = carts.size();
        carts.push_back({r, c, int(f), 0});
        occ[r * w + c] = i;
        order.push_back(i);
        a[r][c] = f % 2 ? '-' : '|';
      } else if (std::string_view(" -|+/\\").find(ch) == std::string_view::npos) {
        throw std::invalid_argument("track glyph");
      }
    }
  }
  if (carts.size() < 2) {
    return {};
  }
  for (std::uint64_t t = 0; t < limit; ++t) {
    std::sort(order.begin(), order.end(), [&](int x, int y) {
      return std::pair{carts[x].r, carts[x].c} < std::pair{carts[y].r, carts[y].c};
    });
    for (int i : order) {
      auto &v = carts[i];
      occ[v.r * w + v.c] = -1;
      v.r += detail::dr[v.d];
      v.c += detail::dc[v.d];
      if (v.r < 0 || v.c < 0 || v.r >= h || v.c >= w || a[v.r][v.c] == ' ') {
        throw std::invalid_argument("off track");
      }
      int &here = occ[v.r * w + v.c];
      if (here >= 0) {
        return RailCrash{{v.r, v.c}, t + 1};
      }
      here = i;
      char ch = a[v.r][v.c];
      if (ch == '/') {
        v.d ^= 1;
      } else if (ch == '\\') {
        v.d ^= 3;
      } else if (ch == '+') {
        v.d = (v.d + v.t + 3) % 4;
        v.t = (v.t + 1) % 3;
      } else if ((ch == '|') != (v.d % 2 == 0)) {
        throw std::invalid_argument("broken rail");
      }
    }
  }
  return {};
}
} // namespace eez::daily::board
