// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedCoprimeRollSequences.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedCoprimeRollSequences.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int separated_coprime_roll_sequences(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative length");
  }
  if (!n) {
    return 1;
  }
  constexpr int M = 1000000007;
  using A = std::array<std::array<int, 7>, 7>;
  A dp{};
  for (int f = 1; f <= 6; ++f) {
    dp[0][f] = 1;
  }
  for (int i = 1; i < n; ++i) {
    A next{};
    for (int x = 0; x <= 6; ++x) {
      for (int y = 1; y <= 6; ++y) {
        for (int z = 1; z <= 6; ++z) {
          if (z != x && z != y && std::gcd(y, z) == 1) {
            auto &v = next[y][z];
            v += dp[x][y];
            if (v >= M) {
              v -= M;
            }
          }
        }
      }
    }
    dp = next;
  }
  int ans = 0;
  for (auto row : dp) {
    for (int v : row) {
      ans += v;
      if (ans >= M) {
        ans -= M;
      }
    }
  }
  return ans;
}
} // namespace eez::daily
