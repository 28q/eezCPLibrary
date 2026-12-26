#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>> rain_dry_lake_assignment(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative lake");
    }
  }
  std::set<int> dry;
  std::map<int, int> last;
  std::vector<int> out(a.size(), -1);
  for (int i = 0; i < (int)a.size(); ++i) {
    if (!a[i]) {
      out[i] = 0;
      dry.insert(i);
      continue;
    }
    auto [p, new_lake] = last.emplace(a[i], i);
    if (!new_lake) {
      auto use = dry.upper_bound(p->second);
      if (use == dry.end()) {
        return std::nullopt;
      }
      out[*use] = a[i];
      dry.erase(use);
      p->second = i;
    }
  }
  return out;
}
} // namespace eez::daily
