#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedWinterModeChanges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedWinterModeChanges.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct WinterModePlan {
  int changes;
  std::vector<bool> winter;
};
inline std::optional<WinterModePlan> limited_winter_mode_changes(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative duration cap");
  }
  int n = (int)a.size(), last = -1, need = 0;
  std::vector<bool> winter(n, false);
  std::vector<std::pair<int, int>> gaps;
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      ++need;
      winter[i] = true;
      if (last >= 0 && last + 1 < i) {
        gaps.emplace_back(i - last - 1, last + 1);
      }
      last = i;
    }
  }
  if (need > k) {
    return std::nullopt;
  }
  if (!need) {
    return WinterModePlan{0, winter};
  }
  int left = k - need;
  std::sort(gaps.begin(), gaps.end());
  for (auto [len, start] : gaps) {
    if (len > left) {
      break;
    }
    left -= len;
    std::fill(winter.begin() + start, winter.begin() + start + len, true);
  }
  if (n - last - 1 <= left) {
    std::fill(winter.begin() + last + 1, winter.end(), true);
  }
  bool old = false;
  int cost = 0;
  for (bool v : winter) {
    cost += v != old;
    old = v;
  }
  return WinterModePlan{cost, winter};
}
} // namespace eez::daily
