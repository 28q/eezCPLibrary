#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalPreferenceResets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalPreferenceResets.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PreferenceBlock {
  int end, value;
};
inline std::vector<PreferenceBlock>
interval_preference_resets(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<PreferenceBlock> out;
  int l = 0, r = 0;
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    auto [lo, hi] = a[i];
    if (lo > hi) {
      throw std::invalid_argument("empty band");
    }
    if (i == 0) {
      l = lo;
      r = hi;
      continue;
    }
    if (hi < l || r < lo) {
      out.push_back({i, l});
      l = lo;
      r = hi;
    } else {
      l = std::max(l, lo);
      r = std::min(r, hi);
    }
  }
  if (!a.empty()) {
    out.push_back({static_cast<int>(a.size()), l});
  }
  return out;
}
} // namespace eez::daily
