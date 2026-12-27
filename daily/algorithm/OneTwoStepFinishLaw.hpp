// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTwoStepFinishLaw.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTwoStepFinishLaw.hpp.html
#pragma once
#include "../math/ModInt.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OneTwoFinishLaw {
  int expected;
  std::vector<int> probability;
};
inline OneTwoFinishLaw one_two_step_finish_law(int target, int percent_two) {
  constexpr int mod = 998244353;
  using M = ModInt<mod>;
  if (target < 0 || percent_two < 0 || percent_two > 100) {
    throw std::invalid_argument("invalid target or rate");
  }
  if (target >= mod) {
    throw std::length_error("factorials must be invertible");
  }
  if (!target) {
    return {0, {1}};
  }
  M p = M(percent_two) / M(100), q = M(1) - p;
  std::vector<M> fact(target + 1, 1), inv(target + 1), pows(target + 1, 1), qows(target + 1, 1);
  for (int i = 1; i <= target; ++i) {
    fact[i] = fact[i - 1] * M(i);
    pows[i] = pows[i - 1] * p;
    qows[i] = qows[i - 1] * q;
  }
  inv[target] = fact[target].inv();
  for (int i = target; i >= 1; --i) {
    inv[i - 1] = inv[i] * M(i);
  }
  auto prob = [&](int steps, int end) {
    int two = end - steps;
    if (two < 0 || two > steps) {
      return M(0);
    }
    return fact[steps] * inv[two] * inv[steps - two] * pows[two] * qows[steps - two];
  };
  OneTwoFinishLaw law{0, std::vector<int>(target + 1)};
  M mean = 0;
  for (int t = 1; t <= target; ++t) {
    M hit = prob(t - 1, target - 1) + p * prob(t - 1, target - 2);
    law.probability[t] = int(hit.value());
    mean += M(t) * hit;
  }
  law.expected = int(mean.value());
  return law;
}
} // namespace eez::daily
