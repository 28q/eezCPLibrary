#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryCooldownWorkdays.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryCooldownWorkdays.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>> mandatory_cooldown_workdays(const std::vector<bool> &a,
                                                                   int k, int cooldown) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0 || cooldown < 0) {
    throw std::invalid_argument("negative schedule parameter");
  }
  int n = static_cast<int>(a.size());
  if (k > n) {
    return std::nullopt;
  }
  std::vector<int> early, late, out;
  for (std::int64_t i = 0; i < n && static_cast<int>(early.size()) < k; ++i) {
    if (a[i]) {
      early.push_back(static_cast<int>(i));
      i += cooldown;
    }
  }
  if (static_cast<int>(early.size()) < k) {
    return std::nullopt;
  }
  for (std::int64_t i = n - 1; i >= 0 && static_cast<int>(late.size()) < k; --i) {
    if (a[i]) {
      late.push_back(static_cast<int>(i));
      i -= cooldown;
    }
  }
  for (int i = 0; i < k; ++i) {
    if (early[i] == late[k - 1 - i]) {
      out.push_back(early[i]);
    }
  }
  return out;
}
} // namespace eez::daily
