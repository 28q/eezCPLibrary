#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalAndPreimage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalAndPreimage.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AndObservation {
  int left, right;
  std::uint32_t value;
};
inline std::optional<std::vector<std::uint32_t>>
interval_and_preimage(int n, const std::vector<AndObservation> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (n < 0) {
    throw std::invalid_argument("negative length");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many positions");
  }
  for (auto [l, r, v] : a) {
    (void)v;
    if (l < 0 || l >= r || r > n) {
      throw std::invalid_argument("invalid interval");
    }
  }
  std::vector<std::uint32_t> ans(n);
  std::vector<int> diff(n + 1), zeros(n + 1);
  for (int bit = 0; bit < 32; ++bit) {
    auto mask = std::uint32_t(1) << bit;
    std::fill(diff.begin(), diff.end(), 0);
    for (auto [l, r, v] : a) {
      if (v & mask) {
        ++diff[l];
        --diff[r];
      }
    }
    int active = 0;
    zeros[0] = 0;
    for (int i = 0; i < n; ++i) {
      active += diff[i];
      if (active) {
        ans[i] |= mask;
      }
      zeros[i + 1] = zeros[i] + !active;
    }
    for (auto [l, r, v] : a) {
      if (!(v & mask) && zeros[l] == zeros[r]) {
        return std::nullopt;
      }
    }
  }
  return ans;
}
} // namespace eez::daily
