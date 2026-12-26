// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t replicated_interval_overlap_growth(int copies, int l1, int r1, int l2, int r2,
                                                       std::int64_t k) {
  using I = std::int64_t;
  using U = std::uint64_t;
  if (copies < 1 || l1 > r1 || l2 > r2 || k < 0) {
    throw std::invalid_argument("invalid intervals or target");
  }
  I h = static_cast<I>(std::max(r1, r2)) - std::min(l1, l2);
  I cross = static_cast<I>(std::min(r1, r2)) - std::max(l1, l2);
  U overlap = static_cast<U>(std::max<I>(0, cross)), gap = static_cast<U>(std::max<I>(0, -cross)),
    cap = static_cast<U>(h) - overlap, n = copies;
  U baseline = n * overlap;
  if (baseline >= static_cast<U>(k)) {
    return 0;
  }
  U need = static_cast<U>(k) - baseline, limit = static_cast<U>(std::numeric_limits<I>::max()) + 1,
    best = limit;
  U edge = cap ? need / cap : 1;
  for (U count : std::array<U, 4>{1, n, std::clamp<U>(edge, 1, n), std::clamp<U>(edge + 1, 1, n)}) {
    U first = count * gap, cheap = count * cap, rest = cheap >= need ? 0 : need - cheap;
    U value = first;
    if (need >= limit - value) {
      value = limit;
    } else {
      value += need;
    }
    if (rest >= limit - value) {
      value = limit;
    } else {
      value += rest;
    }
    best = std::min(best, value);
  }
  if (best == limit) {
    throw std::overflow_error("extension cost");
  }
  return static_cast<I>(best);
}
} // namespace eez::daily
