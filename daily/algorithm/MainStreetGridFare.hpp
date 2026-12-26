// https://28q.github.io/eezCPLibrary/daily/algorithm/MainStreetGridFare.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MainStreetGridFare.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::int64_t main_street_grid_fare(std::int64_t b, std::int64_t k, std::int64_t x,
                                          std::int64_t y, std::int64_t u, std::int64_t v) {
  if (b < 1 || k < 1 || b > 1000000000 || k > 1000000000) {
    throw std::invalid_argument("period/cost");
  }
  for (auto p : {x, y, u, v}) {
    if (p < 0 || p > 1000000000) {
      throw std::invalid_argument("coordinate");
    }
  }
  using P = std::pair<std::int64_t, std::int64_t>;
  auto dist = [](P a, P b) { return std::abs(a.first - b.first) + std::abs(a.second - b.second); };
  auto nearest = [&](P p) {
    auto [x0, y0] = p;
    auto l = x0 / b * b, h = y0 / b * b;
    return std::array<P, 4>{{{l, y0}, {l + b, y0}, {x0, h}, {x0, h + b}}};
  };
  auto road = [&](P a, P z) -> std::int64_t {
    auto x1 = a.first, y1 = a.second, x2 = z.first, y2 = z.second;
    auto d = dist(a, z);
    if (x1 != x2 && x1 % b == 0 && x2 % b == 0 && y1 / b == y2 / b) {
      return d + 2 * std::min(std::min(y1, y2) % b, b - std::max(y1, y2) % b);
    }
    if (y1 != y2 && y1 % b == 0 && y2 % b == 0 && x1 / b == x2 / b) {
      return d + 2 * std::min(std::min(x1, x2) % b, b - std::max(x1, x2) % b);
    }
    return d;
  };
  P s{x, y}, t{u, v};
  std::int64_t ans = k * dist(s, t);
  for (auto a : nearest(s)) {
    for (auto z : nearest(t)) {
      ans = std::min(ans, k * (dist(s, a) + dist(t, z)) + road(a, z));
    }
  }
  return ans;
}
} // namespace eez::daily::board
