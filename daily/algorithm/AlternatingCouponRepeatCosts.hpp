// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingCouponRepeatCosts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingCouponRepeatCosts.hpp.html
#pragma once
#include "../math/ModInt.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CouponRepeatCosts {
  int current, other;
};
inline std::vector<CouponRepeatCosts> alternating_coupon_repeat_costs(int n) {
  constexpr int mod = 998244353;
  using M = ModInt<mod>;
  if (n < 1) {
    throw std::invalid_argument("positive type count required");
  }
  if (n > (mod - 1) / 2) {
    throw std::length_error("state count too large");
  }
  std::vector<CouponRepeatCosts> ans(n + 1);
  M nextA = 0, nextB = 0, scale = M(n).inv();
  for (int i = n - 1; i >= 0; --i) {
    M p = M(i) * scale, q = M(1) - p;
    M current = (p + p * q * nextA + q * nextB) / (M(1) - p * p);
    M other = p * current + q * nextA;
    ans[i] = {int(current.value()), int(other.value())};
    nextA = current;
    nextB = other;
  }
  return ans;
}
} // namespace eez::daily
