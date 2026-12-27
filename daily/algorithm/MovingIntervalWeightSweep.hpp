// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovingIntervalWeightSweep.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MovingIntervalWeightSweep.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MovingWeightInterval {
  std::int64_t weight;
  int anchor;
  std::int64_t num, den;
};
inline MovingWeightInterval moving_interval_weight_sweep(const std::vector<std::array<int, 3>> &pts,
                                                         int width) {
  using I = std::int64_t;
  if (width < 0 || width > 1000000000) {
    throw std::invalid_argument("unsupported interval width");
  }
  if (pts.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many sites");
  }
  for (auto [w, x, v] : pts) {
    if (w < 0 || x < -1000000000 || x > 1000000000 || v < -1000000000 || v > 1000000000) {
      throw std::invalid_argument("invalid moving site");
    }
  }
  struct E {
    I p, q;
    int weight;
    bool end;
  };
  MovingWeightInterval res{0, pts.empty() ? -1 : 0, 0, 1};
  for (int i = 0; i < int(pts.size()); ++i) {
    I sum = 0;
    std::vector<E> ev;
    for (auto [w, x, v] : pts) {
      I dx = I(x) - pts[i][1], dv = I(v) - pts[i][2];
      if (!dv) {
        if (0 <= dx && dx <= width) {
          sum += w;
        }
        continue;
      }
      I lo = dv > 0 ? -dx : dx - width, hi = dv > 0 ? width - dx : dx, den = dv > 0 ? dv : -dv;
      if (hi < 0) {
        continue;
      }
      ev.push_back({std::max<I>(0, lo), den, w, false});
      ev.push_back({hi, den, w, true});
    }
    if (sum > res.weight) {
      res = {sum, i, 0, 1};
    }
    std::sort(ev.begin(), ev.end(), [](const E &a, const E &b) {
      I x = a.p * b.q, y = b.p * a.q;
      return x != y ? x < y : a.end < b.end;
    });
    for (auto e : ev) {
      if (e.end) {
        sum -= e.weight;
      } else {
        sum += e.weight;
        if (sum > res.weight) {
          res = {sum, i, e.p, e.q};
        }
      }
    }
  }
  return res;
}
} // namespace eez::daily
