// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourColorPrecedenceWords.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FourColorPrecedenceWords.hpp.html
#pragma once
#include "../math/PrimeCombinatorics.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline int four_color_precedence_words(int a, int b, int c, int d) {
  constexpr int mod = 998244353;
  if (std::min({a, b, c, d}) < 0) {
    throw std::invalid_argument("negative multiplicity");
  }
  auto lim = std::int64_t(a) + b + c + d;
  if (lim >= mod) {
    throw std::length_error("factorial limit reaches modulus");
  }
  PrimeCombinatorics comb(mod, unsigned(lim));
  if (a == 0) {
    return int(comb.choose(b + c + d, c));
  }
  std::uint64_t out = 0;
  for (int i = 0; i <= b; ++i) {
    out = (out + std::uint64_t(comb.choose(a - 1 + i, i)) * comb.choose(b - i + c + d, c)) % mod;
  }
  return int(out);
}
} // namespace eez::daily
