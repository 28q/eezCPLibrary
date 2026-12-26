#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectedHousePainting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectedHousePainting.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t reflected_house_painting(const std::vector<std::array<int, 3>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() % 2) {
    throw std::invalid_argument("even sequence required");
  }
  constexpr auto inf = std::numeric_limits<std::int64_t>::max();
  using Table = std::array<std::array<std::int64_t, 3>, 3>;
  Table dp{};
  for (std::size_t i = 0; i < a.size() / 2; ++i) {
    Table nd;
    for (auto &row : nd) {
      row.fill(inf);
    }
    for (int x = 0; x < 3; ++x) {
      for (int y = 0; y < 3; ++y) {
        if (x != y) {
          std::int64_t best = inf;
          for (int u = 0; u < 3; ++u) {
            for (int v = 0; v < 3; ++v) {
              if (u != x && v != y) {
                best = std::min(best, dp[u][v]);
              }
            }
          }
          if (best != inf) {
            nd[x][y] = best + a[i][x] + a[a.size() - 1 - i][y];
          }
        }
      }
    }
    dp = nd;
  }
  std::int64_t best = inf;
  for (auto &row : dp) {
    best = std::min(best, *std::min_element(row.begin(), row.end()));
  }
  return best;
}
} // namespace eez::daily
