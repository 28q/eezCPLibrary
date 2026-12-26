#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/XorMembershipFlipIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/XorMembershipFlipIndex.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class XorMembershipFlipIndex {
  std::vector<std::uint32_t> pref_;
  std::array<std::uint32_t, 2> totals_{};

public:
  XorMembershipFlipIndex(const std::vector<std::uint32_t> &a, const std::vector<bool> &bits) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (a.size() != bits.size()) {
      throw std::invalid_argument("different lengths");
    }
    pref_.resize(a.size() + 1);
    for (std::size_t i = 0; i < a.size(); ++i) {
      pref_[i + 1] = pref_[i] ^ a[i];
      totals_[bits[i]] ^= a[i];
    }
  }
  void flip(int l, int r) {
    if (l < 0 || l > r || static_cast<std::size_t>(r) >= pref_.size()) {
      throw std::out_of_range("invalid interval");
    }
    auto v = pref_[l] ^ pref_[r];
    totals_[0] ^= v;
    totals_[1] ^= v;
  }
  std::uint32_t value(bool group) const { return totals_[group]; }
};
} // namespace eez::daily
