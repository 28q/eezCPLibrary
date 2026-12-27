// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSubsetTargetProbability.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSubsetTargetProbability.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int dice_subset_target_probability(const std::vector<int> &a, int target) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  constexpr int M = 998244353;
  using I = std::int64_t;
  if (target < 0 || target > 18) {
    throw std::invalid_argument("target outside exact mask domain");
  }
  for (int f : a) {
    if (f <= 0 || f % M == 0) {
      throw std::invalid_argument("invalid die");
    }
  }
  if (!target) {
    return 1;
  }
  int states = 1 << target, mask = states - 1;
  std::vector<int> dp(states);
  dp[0] = 1;
  auto power = [](I x, int e) {
    I r = 1;
    for (; e; e /= 2, x = x * x % M) {
      if (e % 2) {
        r = r * x % M;
      }
    }
    return r;
  };
  for (int f : a) {
    int top = std::min(f, target);
    std::vector<int> next(states);
    for (int s = 0; s < states; ++s) {
      if (dp[s]) {
        auto add = [&](int z, I n) { next[z] = int((next[z] + n * dp[s]) % M); };
        add(s, f - top);
        for (int v = 1; v <= top; ++v) {
          unsigned bits = (static_cast<unsigned>(s) << v) | (1U << (v - 1));
          add(int((unsigned(s) | bits) & unsigned(mask)), 1);
        }
      }
    }
    I inv = power(f, M - 2);
    for (int &x : next) {
      x = int(x * inv % M);
    }
    dp.swap(next);
  }
  I ans = 0;
  for (int s = states / 2; s < states; ++s) {
    ans += dp[s];
  }
  return int(ans % M);
}
} // namespace eez::daily
