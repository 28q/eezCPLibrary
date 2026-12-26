// https://28q.github.io/eezCPLibrary/daily/algorithm/RunwayRampLines.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunwayRampLines.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<std::vector<int>, std::vector<int>> runway_ramp_lines(const Matrix &a,
                                                                       int length) {
  auto [h, w] = detail::shape(a);
  if (length <= 0 || !h || !w) {
    throw std::invalid_argument("dimensions or ramp");
  }
  std::pair<std::vector<int>, std::vector<int>> out;
  for (int axis = 0; axis < 2; ++axis) {
    int lines = axis ? w : h, len = axis ? h : w;
    for (int s = 0; s < lines; ++s) {
      auto at = [&](int j) { return axis ? a[j][s] : a[s][j]; };
      bool valid = true;
      for (int l = 0; l < len;) {
        int r = l + 1;
        while (r < len && at(r) == at(l)) {
          ++r;
        }
        if (r < len && std::abs(std::int64_t(at(r)) - at(l)) > 1) {
          valid = false;
          break;
        }
        int ends = (l > 0 && at(l - 1) > at(l)) + (r < len && at(r) > at(l));
        if (std::int64_t(ends) * length > r - l) {
          valid = false;
          break;
        }
        l = r;
      }
      if (valid) {
        (axis ? out.second : out.first).push_back(s);
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
