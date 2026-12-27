// https://28q.github.io/eezCPLibrary/daily/algorithm/AreaCappedRectangleLedger.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AreaCappedRectangleLedger.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class AreaCappedRectangleLedger {
  using L = std::int64_t;
  std::vector<L> val;

public:
  explicit AreaCappedRectangleLedger(const Matrix &a) {
    auto [h, w] = detail::shape(a);
    if (h > 100 || w > 100) {
      throw std::length_error("side");
    }
    std::vector<std::vector<L>> p(h + 1, std::vector<L>(w + 1));
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        p[i + 1][j + 1] = p[i + 1][j] + p[i][j + 1] - p[i][j] + a[i][j];
      }
    }
    val.assign(h * w + 1, std::numeric_limits<L>::min());
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        for (int r = i + 1; r <= h; ++r) {
          for (int c = j + 1; c <= w; ++c) {
            int area = (r - i) * (c - j);
            val[area] = std::max(val[area], p[r][c] - p[r][j] - p[i][c] + p[i][j]);
          }
        }
      }
    }
    for (std::size_t k = 1; k < val.size(); ++k) {
      val[k] = std::max(val[k], val[k - 1]);
    }
  }
  std::optional<L> best(int p) const {
    if (p < 0) {
      throw std::invalid_argument("area");
    }
    if (!p || val.size() == 1) {
      return std::nullopt;
    }
    return val[std::min<std::size_t>(p, val.size() - 1)];
  }
};
} // namespace eez::daily::board
