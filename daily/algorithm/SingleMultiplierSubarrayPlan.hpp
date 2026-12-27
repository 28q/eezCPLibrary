#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMultiplierSubarrayPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMultiplierSubarrayPlan.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SingleMultiplierPlan {
  std::int64_t score;
  int l, r, mul_l, mul_r;
};
inline SingleMultiplierPlan single_multiplier_subarray_plan(const std::vector<int> &a,
                                                            int multiplier) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const I x = multiplier;
  I mag = std::max<I>(1, x < 0 ? -x : x), cap = std::numeric_limits<I>::max() / mag;
  for (I v : a) {
    I d = v < 0 ? -v : v;
    if (d > cap) {
      throw std::overflow_error("absolute sum bound");
    }
    cap -= d;
  }
  std::array<std::optional<SingleMultiplierPlan>, 3> dp;
  SingleMultiplierPlan best{0, 0, 0, 0, 0};
  for (int i = 0; i < (int)a.size(); ++i) {
    I v = a[i];
    std::array<std::optional<SingleMultiplierPlan>, 3> next;
    auto offer = [&](int j, SingleMultiplierPlan p) {
      if (!next[j] || p.score > next[j]->score) {
        next[j] = p;
      }
      if (p.score > best.score) {
        best = p;
      }
    };
    offer(0, {v, i, i + 1, i + 1, i + 1});
    offer(1, {x * v, i, i + 1, i, i + 1});
    for (int j = 0; j < 3; ++j) {
      if (dp[j]) {
        auto p = *dp[j];
        ++p.r;
        if (j <= 1) {
          auto z = p;
          z.score += x * v;
          if (j == 0) {
            z.mul_l = i;
          }
          z.mul_r = i + 1;
          offer(1, z);
        }
        p.score += v;
        if (!j) {
          p.mul_l = p.mul_r = i + 1;
        }
        offer(j ? 2 : 0, p);
      }
    }
    dp = next;
  }
  return best;
}
} // namespace eez::daily
