// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConservedLowerBoundRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConservedLowerBoundRepairs.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ConservedLowerBoundPlan {
  std::vector<int> values, changed;
};
inline std::optional<ConservedLowerBoundPlan>
conserved_lower_bound_repairs(const std::vector<int> &a, const std::vector<int> &lower) {
  using I = std::int64_t;
  if (a.size() != lower.size()) {
    throw std::invalid_argument("length mismatch");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<std::pair<I, int>> donors;
  ConservedLowerBoundPlan q{a, {}};
  I deficit = 0;
  for (int i = 0; i < int(a.size()); ++i) {
    I d = I(a[i]) - lower[i];
    if (d < 0) {
      deficit -= d;
      q.values[i] = lower[i];
      q.changed.push_back(i);
    } else if (d > 0) {
      donors.emplace_back(d, i);
    }
  }
  std::sort(donors.rbegin(), donors.rend());
  for (auto [available, i] : donors) {
    if (!deficit) {
      break;
    }
    I spent = std::min(available, deficit);
    q.values[i] = int(I(a[i]) - spent);
    q.changed.push_back(i);
    deficit -= spent;
  }
  if (deficit) {
    return std::nullopt;
  }
  std::sort(q.changed.begin(), q.changed.end());
  return q;
}
} // namespace eez::daily
