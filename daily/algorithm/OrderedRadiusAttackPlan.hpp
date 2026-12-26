#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRadiusAttackPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRadiusAttackPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RadiusAttackPlan {
  std::int64_t attacks;
  std::vector<std::pair<std::int64_t, std::int64_t>> batches;
};
// Each hit centered at x damages every target in [x-radius,x+radius].
inline RadiusAttackPlan ordered_radius_attack_plan(std::vector<std::pair<int, int>> points,
                                                   int radius, int damage) {
  if (radius < 0 || damage <= 0) {
    throw std::invalid_argument("invalid attack parameters");
  }
  if (points.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many targets");
  }
  std::sort(points.begin(), points.end());
  RadiusAttackPlan ans{0, {}};
  std::vector<std::pair<std::int64_t, std::int64_t>> active;
  std::size_t first = 0;
  std::int64_t units = 0;
  for (auto [x, hp] : points) {
    if (hp < 0) {
      throw std::invalid_argument("negative health");
    }
    while (first < active.size() && active[first].first < x) {
      units -= active[first].second;
      ++first;
    }
    auto need = (std::int64_t(hp) + damage - 1) / damage;
    if (need > units) {
      auto more = need - units;
      const auto center = std::int64_t(x) + radius;
      ans.attacks += more;
      ans.batches.emplace_back(center, more);
      active.emplace_back(center + radius, more);
      units = need;
    }
  }
  return ans;
}
} // namespace eez::daily
