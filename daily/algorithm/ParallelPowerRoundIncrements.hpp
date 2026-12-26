// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelPowerRoundIncrements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelPowerRoundIncrements.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ParallelPowerRounds {
  int rounds = 0;
  std::vector<std::uint64_t> mask;
};
inline ParallelPowerRounds parallel_power_round_increments(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  ParallelPowerRounds p;
  int hi = std::numeric_limits<int>::min();
  for (int x : a) {
    hi = std::max(hi, x);
    auto d = static_cast<std::uint64_t>(static_cast<std::int64_t>(hi) - x);
    p.mask.push_back(d);
    p.rounds = std::max(p.rounds, static_cast<int>(std::bit_width(d)));
  }
  return p;
}
} // namespace eez::daily
