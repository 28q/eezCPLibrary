// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatedBoardWrap.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatedBoardWrap.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct WrappedBoard {
  long double x, y, width, height, clockwise_degrees;
};
using BoardWrapPoint = std::pair<long double, long double>;
struct BoardWrapping {
  long double area, frame, utilization;
  std::vector<BoardWrapPoint> hull;
};
inline BoardWrapping rotated_board_wrap(const std::vector<WrappedBoard> &a) {
  using P = BoardWrapPoint;
  std::vector<P> p;
  long double area = 0;
  for (auto b : a) {
    if (!(b.width > 0 && b.height > 0) || !std::isfinite(b.x) || !std::isfinite(b.y) ||
        !std::isfinite(b.clockwise_degrees) || !std::isfinite(b.width) ||
        !std::isfinite(b.height)) {
      throw std::invalid_argument("board");
    }
    long double t = -b.clockwise_degrees * std::acos(-1.L) / 180, c = std::cos(t), s = std::sin(t);
    area += b.width * b.height;
    for (int i : {-1, 1}) {
      for (int j : {-1, 1}) {
        long double u = i * b.width / 2, v = j * b.height / 2;
        p.emplace_back(b.x + c * u - s * v, b.y + s * u + c * v);
      }
    }
  }
  if (p.empty()) {
    return {0, 0, 0, {}};
  }
  std::sort(p.begin(), p.end());
  p.erase(std::unique(p.begin(), p.end()), p.end());
  auto cross = [](P a, P b, P c) {
    return (b.first - a.first) * (c.second - a.second) -
           (b.second - a.second) * (c.first - a.first);
  };
  std::vector<P> q;
  for (int side = 0; side < 2; ++side) {
    auto base = q.size();
    for (P x : p) {
      while (q.size() >= base + 2 && cross(q[q.size() - 2], q.back(), x) <= 0) {
        q.pop_back();
      }
      q.push_back(x);
    }
    q.pop_back();
    std::reverse(p.begin(), p.end());
  }
  long double frame = 0;
  for (std::size_t i = 1; i + 1 < q.size(); ++i) {
    frame += cross(q[0], q[i], q[i + 1]) / 2;
  }
  if (!(frame > 0)) {
    throw std::domain_error("degenerate numerical hull");
  }
  return {area, frame, area / frame, std::move(q)};
}
} // namespace eez::daily::board
