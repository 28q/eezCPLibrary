// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingStairWalkCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingStairWalkCounts.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace eez::daily {
inline std::uint64_t doubling_stair_walk_counts(std::uint32_t k) {
  using U = std::uint64_t;
  std::array<U, 34> row{};
  row[0] = 1;
  U total = 0;
  for (int j = 0; j <= 32; ++j) {
    for (int t = j + 1; t >= 1; --t) {
      row[t] += row[t - 1];
    }
    U pos = U(1) << j;
    if (pos >= k && pos - k <= U(j + 1)) {
      total += row[pos - k];
    }
  }
  return total;
}
} // namespace eez::daily
