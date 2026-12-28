// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTargetXorCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTargetXorCuts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <map>
#include <array>
namespace eez::daily {
struct AlternatingXorCount {
  int odd, even;
};
inline AlternatingXorCount alternating_target_xor_cuts(const std::vector<std::uint32_t> &a,
                                                       std::uint32_t u, std::uint32_t v) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  constexpr int M = 1000000007;
  std::map<std::uint32_t, std::array<int, 2>> dp;
  dp[0][0] = 1;
  AlternatingXorCount res{0, 1};
  std::uint32_t p = 0;
  for (auto x : a) {
    p ^= x;
    res = {dp[p ^ u][0], dp[p ^ v][1]};
    auto &f = dp[p];
    f[0] = (f[0] + res.even) % M;
    f[1] = (f[1] + res.odd) % M;
  }
  return res;
}
} // namespace eez::daily
