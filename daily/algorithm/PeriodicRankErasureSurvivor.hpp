#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicRankErasureSurvivor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicRankErasureSurvivor.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> periodic_rank_erasure_survivor(std::uint64_t n,
                                                                   std::uint64_t divisor,
                                                                   std::uint64_t rounds,
                                                                   std::uint64_t rank) {
  if (divisor == 0) {
    throw std::invalid_argument("zero divisor");
  }
  if (rank >= n || (divisor == 1 && rounds > 0)) {
    return std::nullopt;
  }
  if (!rounds) {
    return rank;
  }
  const auto base = divisor - 1;
  while (rounds) {
    const auto q = rank / base;
    if (!q) {
      break;
    }
    const auto gap = base - rank % base;
    const auto t = std::min(rounds, 1 + (gap - 1) / q);
    if (t > (n - 1 - rank) / q) {
      return std::nullopt;
    }
    rank += t * q;
    rounds -= t;
  }
  return rank;
}
} // namespace eez::daily
