// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDigitFieldRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDigitFieldRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> ordered_digit_field_route(const Bits &g,
                                                             const std::string &marks) {
  auto [h, w] = detail::shape(g);
  if (marks.empty()) {
    return 0;
  }
  if (!h || !w) {
    return {};
  }
  using I = std::int64_t;
  constexpr I inf = std::numeric_limits<I>::max() / 2;
  std::vector<I> d(h * w, inf);
  for (int p = 0; p < h * w; ++p) {
    if (g[p / w][p % w] == marks[0]) {
      d[p] = 0;
    }
  }
  for (std::size_t k = 1; k < marks.size(); ++k) {
    for (int r = 0; r < h; ++r) {
      for (int c = 1; c < w; ++c) {
        int p = r * w + c;
        d[p] = std::min(d[p], d[p - 1] + 1);
      }
      for (int c = w - 2; c >= 0; --c) {
        int p = r * w + c;
        d[p] = std::min(d[p], d[p + 1] + 1);
      }
    }
    for (int r = 1; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int p = r * w + c;
        d[p] = std::min(d[p], d[p - w] + 1);
      }
    }
    for (int r = h - 2; r >= 0; --r) {
      for (int c = 0; c < w; ++c) {
        int p = r * w + c;
        d[p] = std::min(d[p], d[p + w] + 1);
      }
    }
    for (int p = 0; p < h * w; ++p) {
      if (g[p / w][p % w] != marks[k]) {
        d[p] = inf;
      }
    }
  }
  I z = *std::min_element(d.begin(), d.end());
  if (z == inf) {
    return {};
  }
  return z;
}
} // namespace eez::daily::board
