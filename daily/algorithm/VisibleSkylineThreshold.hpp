// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisibleSkylineThreshold.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/VisibleSkylineThreshold.hpp.html
#pragma once
#include "../math/RationalCompare.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SkylineThreshold {
  std::int64_t numerator;
  int denominator, front, back;
};
inline std::optional<SkylineThreshold>
visible_skyline_threshold(const std::vector<std::pair<int, int>> &buildings) {
  if (buildings.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many buildings");
  }
  std::optional<SkylineThreshold> best;
  for (int i = 0; i < int(buildings.size()); ++i) {
    auto [x, h] = buildings[i];
    if (x <= 0 || h < 0 || (i && x <= buildings[i - 1].first)) {
      throw std::invalid_argument(
          "positions must increase from positive x and heights be nonnegative");
    }
    if (!i) {
      continue;
    }
    auto [u, v] = buildings[i - 1];
    auto top = std::int64_t(x) * v - std::int64_t(u) * h;
    int den = x - u;
    if (top >= 0 && (!best || rational_compare(top, den, best->numerator, best->denominator) > 0)) {
      best = SkylineThreshold{top, den, i - 1, i};
    }
  }
  return best;
}
} // namespace eez::daily
