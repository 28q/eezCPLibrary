// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborDistinctFaceChoices.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborDistinctFaceChoices.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int neighbor_distinct_face_choices(const std::vector<std::array<int, 2>> &cards,
                                          int mod = 998244353) {
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  if (cards.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many cards");
  }
  if (cards.empty()) {
    return 1 % mod;
  }
  std::array<std::int64_t, 2> w{1, 1};
  for (std::size_t i = 1; i < cards.size(); ++i) {
    std::array<std::int64_t, 2> t{};
    for (int a = 0; a < 2; ++a) {
      for (int b = 0; b < 2; ++b) {
        if (cards[i - 1][a] != cards[i][b]) {
          t[b] += w[a];
        }
      }
    }
    w = {t[0] % mod, t[1] % mod};
  }
  return int((w[0] + w[1]) % mod);
}
} // namespace eez::daily
