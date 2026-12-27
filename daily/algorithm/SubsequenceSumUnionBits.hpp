// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceSumUnionBits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceSumUnionBits.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t subsequence_sum_union_bits(const std::vector<std::uint32_t> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::array<std::uint64_t, 64> cnt{};
  for (auto x : a) {
    for (int b = 0; b < 32; ++b) {
      cnt[b] += (x >> b) & 1u;
    }
  }
  std::uint64_t ans = 0;
  for (int b = 0; b < 63; ++b) {
    if (cnt[b]) {
      ans |= std::uint64_t(1) << b;
    }
    cnt[b + 1] += cnt[b] / 2;
  }
  if (cnt[63]) {
    ans |= std::uint64_t(1) << 63;
  }
  return ans;
}
} // namespace eez::daily
