// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorAdjacentPairSplits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorAdjacentPairSplits.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t>
equal_xor_adjacent_pair_splits(const std::vector<std::uint32_t> &a) {
  using U = std::uint64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<U> out;
  std::map<std::uint32_t, std::pair<U, U>> pos;
  pos[0] = {1, 0};
  std::uint32_t x = 0;
  for (std::size_t i = 0; i < a.size(); ++i) {
    x ^= a[i];
    auto &[amount, sum] = pos[x];
    out.push_back(U(i) * amount - sum);
    ++amount;
    sum += i + 1;
  }
  return out;
}
} // namespace eez::daily
