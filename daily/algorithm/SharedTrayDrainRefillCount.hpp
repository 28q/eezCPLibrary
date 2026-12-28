// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedTrayDrainRefillCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTrayDrainRefillCount.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t shared_tray_drain_refill_count(std::vector<int> piles) {
  using U = std::uint64_t;
  if (piles.empty()) {
    return 1;
  }
  if (piles.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many piles");
  }
  for (int x : piles) {
    if (x < 0) {
      throw std::invalid_argument("negative pile");
    }
  }
  std::sort(piles.begin(), piles.end());
  auto floor_sum = [](U n, U m, U a, U b) {
    U ans = 0;
    while (true) {
      if (a >= m) {
        ans += n * (n - 1) / 2 * (a / m);
        a %= m;
      }
      if (b >= m) {
        ans += n * (b / m);
        b %= m;
      }
      U y = a * n + b;
      if (y < m) {
        return ans;
      }
      n = y / m;
      b = y % m;
      std::swap(a, m);
    }
  };
  U n = piles.size(), drained = U(piles.front()) * n, total = 0;
  for (std::size_t i = 0; i < piles.size();) {
    std::size_t j = i + 1;
    while (j < piles.size() && piles[j] == piles[i]) {
      ++j;
    }
    U width = j == piles.size() ? 1 : U(piles[j] - piles[i]);
    total += width + floor_sum(width, n, n - j, drained);
    drained += width * (n - j);
    i = j;
  }
  return total;
}
} // namespace eez::daily
