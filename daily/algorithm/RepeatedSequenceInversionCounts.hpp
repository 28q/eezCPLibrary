// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedSequenceInversionCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedSequenceInversionCounts.hpp.html
#pragma once
#include "InversionCount.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RepeatedSequenceInversionCounts {
  using U = std::uint64_t;
  static constexpr U mod = 1000000007;
  U inside = 0, cross = 0;

public:
  explicit RepeatedSequenceInversionCounts(const std::vector<int> &a) {
    if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    inside = inversion_count(a) % mod;
    auto v = a;
    std::sort(v.begin(), v.end());
    for (std::size_t l = 0; l < v.size();) {
      std::size_t r = l + 1;
      while (r < v.size() && v[r] == v[l]) {
        ++r;
      }
      cross = (cross + U(l) * (r - l)) % mod;
      l = r;
    }
  }
  int count(U repetitions) const {
    U k = repetitions % mod, choose = k * ((k + mod - 1) % mod) % mod * 500000004 % mod;
    return int((k * inside + choose * cross) % mod);
  }
};
} // namespace eez::daily
