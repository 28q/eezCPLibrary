// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingDiceFinishRace.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDiceFinishRace.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int alternating_dice_finish_race(int goal, int a, int b, int p, int q) {
  using I = std::int64_t;
  constexpr int mod = 998244353;
  if (goal <= 0 || std::min(a, b) < 0 || std::max(a, b) >= goal || std::min(p, q) < 1 ||
      std::max(p, q) >= mod) {
    throw std::invalid_argument("invalid race");
  }
  if (goal > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("race too long");
  }
  auto finish = [](int d, int sides) {
    I inv = 1, r = sides;
    for (int e = mod - 2; e; e >>= 1) {
      if (e & 1) {
        inv = inv * r % mod;
      }
      r = r * r % mod;
    }
    std::vector<I> old(d), next(d), result(d + 1);
    old[0] = 1;
    I alive = 1;
    for (int t = 1; t <= d; ++t) {
      I window = 0, after = 0;
      for (int j = 0; j < d; ++j) {
        if (j) {
          window += old[j - 1];
        }
        if (j > sides) {
          window -= old[j - sides - 1];
        }
        window = (window + mod) % mod;
        next[j] = window * inv % mod;
        after = (after + next[j]) % mod;
      }
      result[t] = (alive - after + mod) % mod;
      alive = after;
      old.swap(next);
    }
    return result;
  };
  auto left = finish(goal - a, p), right = finish(goal - b, q);
  I surv = 1, ans = 0;
  for (std::size_t t = 1; t < left.size(); ++t) {
    ans = (ans + left[t] * surv) % mod;
    if (t < right.size()) {
      surv = (surv - right[t] + mod) % mod;
    }
  }
  return int(ans);
}
} // namespace eez::daily
