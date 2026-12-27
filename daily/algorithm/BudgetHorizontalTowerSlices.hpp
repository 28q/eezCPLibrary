// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetHorizontalTowerSlices.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetHorizontalTowerSlices.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t> budget_horizontal_tower_slices(const std::vector<int> &a,
                                                                  std::int64_t cap) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  if (cap < 0) {
    throw std::invalid_argument("negative capacity");
  }
  auto v = a;
  std::sort(v.begin(), v.end(), std::greater<int>());
  I used = 0, closed = 0;
  for (int i = 1; i < (int)v.size(); ++i) {
    I layers = static_cast<I>(v[i - 1]) - v[i], w = i;
    if (!layers) {
      continue;
    }
    if (w > cap) {
      return std::nullopt;
    }
    if (used) {
      I t = std::min(layers, (cap - used) / w);
      layers -= t;
      used += t * w;
      if (layers) {
        ++closed;
        used = 0;
      }
    }
    if (layers) {
      I per = cap / w, full = (layers - 1) / per;
      closed += full;
      used = (layers - full * per) * w;
    }
  }
  return closed + (used > 0);
}
} // namespace eez::daily
