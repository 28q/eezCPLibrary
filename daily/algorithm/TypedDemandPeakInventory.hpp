#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TypedDemandPeakInventory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TypedDemandPeakInventory.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TypedPeakPlan {
  int peak;
  std::vector<int> supplies;
};
inline std::optional<TypedPeakPlan>
typed_demand_peak_inventory(const std::vector<std::pair<bool, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  std::map<int, int> need;
  std::vector<bool> take(n);
  for (int i = n - 1; i >= 0; --i) {
    auto [s, v] = a[i];
    if (!s) {
      ++need[v];
    } else {
      auto it = need.find(v);
      if (it != need.end()) {
        take[i] = true;
        if (--it->second == 0) {
          need.erase(it);
        }
      }
    }
  }
  if (!need.empty()) {
    return std::nullopt;
  }
  int have = 0;
  TypedPeakPlan p{0, {}};
  for (int i = 0; i < n; ++i) {
    if (take[i]) {
      p.supplies.push_back(i);
      ++have;
    } else if (!a[i].first) {
      --have;
    }
    p.peak = std::max(p.peak, have);
  }
  return p;
}
} // namespace eez::daily
