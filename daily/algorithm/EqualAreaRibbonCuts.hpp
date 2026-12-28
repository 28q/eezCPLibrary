// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualAreaRibbonCuts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualAreaRibbonCuts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <cmath>

namespace eez::daily::board {
struct RibbonPoint {
  long double x, y;
};
struct RibbonSlices {
  long double area;
  std::vector<long double> cuts;
};
inline RibbonSlices equal_area_ribbon_cuts(const std::vector<RibbonPoint> &lo,
                                           const std::vector<RibbonPoint> &hi, int g) {
  if (g < 1 || lo.size() < 2 || hi.size() < 2 || lo.front().x != hi.front().x ||
      lo.back().x != hi.back().x) {
    throw std::invalid_argument("endpoints");
  }
  std::vector<long double> x;
  for (auto *p : {&lo, &hi}) {
    for (std::size_t i = 0; i < p->size(); ++i) {
      auto a = (*p)[i];
      if (!std::isfinite(a.x) || !std::isfinite(a.y) || (i && a.x <= (*p)[i - 1].x)) {
        throw std::invalid_argument("order");
      }
      x.push_back(a.x);
    }
  }
  std::sort(x.begin(), x.end());
  x.erase(std::unique(x.begin(), x.end()), x.end());
  auto at = [](auto &v, long double t, std::size_t &k) {
    while (k + 2 < v.size() && t >= v[k + 1].x) {
      ++k;
    }
    auto a = v[k], b = v[k + 1];
    return a.y + (b.y - a.y) * ((t - a.x) / (b.x - a.x));
  };
  std::vector<long double> y(x.size()), pre(x.size());
  std::size_t u = 0, v = 0;
  for (std::size_t i = 0; i < x.size(); ++i) {
    y[i] = at(hi, x[i], u) - at(lo, x[i], v);
    if (y[i] < 0) {
      throw std::invalid_argument("crossing");
    }
    if (i) {
      pre[i] = pre[i - 1] + (x[i] - x[i - 1]) * (y[i] + y[i - 1]) / 2;
    }
  }
  if (!std::isfinite(pre.back()) || pre.back() <= 0) {
    throw std::invalid_argument("area");
  }
  RibbonSlices z{pre.back(), {}};
  std::size_t k = 0;
  for (int i = 1; i < g; ++i) {
    auto target = z.area * (static_cast<long double>(i) / g);
    while (k + 2 < x.size() && pre[k + 1] < target) {
      ++k;
    }
    long double a = 0, b = 1, dx = x[k + 1] - x[k];
    for (int j = 0; j < 80; ++j) {
      auto t = (a + b) / 2;
      if (pre[k] + dx * t * (y[k] + t * (y[k + 1] - y[k]) / 2) < target) {
        a = t;
      } else {
        b = t;
      }
    }
    z.cuts.push_back(x[k] + dx * (a + b) / 2);
  }
  return z;
}
} // namespace eez::daily::board
