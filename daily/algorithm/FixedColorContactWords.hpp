// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedColorContactWords.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedColorContactWords.hpp.html
#pragma once
#include "../math/PrimeCombinatorics.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline int fixed_color_contact_words(int red, int green, int blue, int count) {
  constexpr int mod = 998244353;
  if (red < 0 || green < 0 || blue < 0 || count < 0) {
    throw std::invalid_argument("negative multiplicity");
  }
  if (count > std::min(red, green)) {
    return 0;
  }
  auto lim = std::int64_t(blue) + std::max(red, green);
  if (lim >= mod) {
    throw std::length_error("factorial limit reaches modulus");
  }
  int m = blue + count;
  PrimeCombinatorics c(mod, unsigned(lim));
  std::uint64_t ans = c.choose(blue + red, m);
  ans = ans * c.choose(blue + green, m) % mod;
  return int(ans * c.choose(m, count) % mod);
}
} // namespace eez::daily
