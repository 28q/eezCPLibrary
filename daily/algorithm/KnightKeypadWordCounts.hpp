// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightKeypadWordCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightKeypadWordCounts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
using KnightKeyCounts = std::array<std::array<std::uint32_t, 10>, 10>;
inline KnightKeyCounts knight_keypad_word_counts(std::uint64_t length, std::uint32_t mod) {
  if (!length || !mod) {
    throw std::invalid_argument("positive length/mod");
  }
  constexpr Cell pos[] = {{3, 1}, {0, 0}, {0, 1}, {0, 2}, {1, 0},
                          {1, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}};
  KnightKeyCounts m{}, z{};
  for (int i = 0; i < 10; ++i) {
    z[i][i] = 1 % mod;
    for (int j = 0; j < 10; ++j) {
      if (std::abs(pos[i].r - pos[j].r) * std::abs(pos[i].c - pos[j].c) == 2) {
        m[i][j] = 1 % mod;
      }
    }
  }
  auto mul = [&](const auto &a, const auto &b) {
    KnightKeyCounts ans{};
    for (int i = 0; i < 10; ++i) {
      for (int k = 0; k < 10; ++k) {
        for (int j = 0; j < 10; ++j) {
          ans[i][j] = (std::uint64_t(a[i][k]) * b[k][j] + ans[i][j]) % mod;
        }
      }
    }
    return ans;
  };
  for (--length; length; length >>= 1) {
    if (length & 1) {
      z = mul(z, m);
    }
    m = mul(m, m);
  }
  return z;
}
} // namespace eez::daily::board
