#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloorMultiplePreimage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FloorMultiplePreimage.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t, std::uint64_t>>
floor_multiple_preimage(const std::vector<std::uint64_t> &a, std::uint64_t lo, std::uint64_t hi,
                        std::uint64_t cap) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (lo > hi || std::find(a.begin(), a.end(), 0) != a.end()) {
    throw std::invalid_argument("invalid goal or zero unit");
  }
  hi = std::min(hi, cap);
  if (lo > hi) {
    return std::nullopt;
  }
  for (auto it = a.rbegin(); it != a.rend(); ++it) {
    auto d = *it, first = lo / d + (lo % d != 0), last = hi / d;
    if (first > last) {
      return std::nullopt;
    }
    lo = first * d;
    auto base = last * d;
    hi = base + std::min(cap - base, d - 1);
  }
  return std::pair(lo, hi);
}
} // namespace eez::daily
