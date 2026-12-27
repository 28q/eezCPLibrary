// https://28q.github.io/eezCPLibrary/daily/algorithm/PointQuotaBoundingRectangle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointQuotaBoundingRectangle.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct QuotaRectangle {
  std::uint64_t area;
  Cell lo, hi;
};
inline std::optional<QuotaRectangle> point_quota_bounding_rectangle(std::vector<Cell> p, int k) {
  if (k < 1) {
    throw std::invalid_argument("quota");
  }
  if (std::size_t(k) > p.size()) {
    return {};
  }
  std::vector<int> xs;
  for (auto a : p) {
    xs.push_back(a.c);
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  std::sort(p.begin(), p.end(), [](auto a, auto b) { return a.r < b.r; });
  std::optional<QuotaRectangle> out;
  std::vector<int> ys;
  ys.reserve(p.size());
  for (std::size_t i = 0; i < xs.size(); ++i) {
    for (std::size_t j = i; j < xs.size(); ++j) {
      ys.clear();
      for (auto a : p) {
        if (xs[i] <= a.c && a.c <= xs[j]) {
          ys.push_back(a.r);
        }
      }
      for (std::size_t r = k - 1; r < ys.size(); ++r) {
        int lo = ys[r - (k - 1)], hi = ys[r];
        auto area =
            std::uint64_t(std::int64_t(xs[j]) - xs[i]) * std::uint64_t(std::int64_t(hi) - lo);
        if (!out || area < out->area) {
          out = QuotaRectangle{area, {lo, xs[i]}, {hi, xs[j]}};
        }
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
