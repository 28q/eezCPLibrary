// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpperBoundedXorSumChoice.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UpperBoundedXorSumChoice.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct UpperBoundedXorChoice {
  std::uint64_t sum, x;
};
inline UpperBoundedXorChoice upper_bounded_xor_sum_choice(const std::vector<std::uint64_t> &v,
                                                          std::uint64_t k) {
  using U = std::uint64_t;
  if (v.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  using O = std::optional<UpperBoundedXorChoice>;
  std::array<O, 2> dp{UpperBoundedXorChoice{0, 0}, std::nullopt};
  auto put = [](O &b, UpperBoundedXorChoice z) {
    if (!b || z.sum > b->sum || (z.sum == b->sum && z.x < b->x)) {
      b = z;
    }
  };
  for (int i = 63; i >= 0; --i) {
    U ones = 0;
    for (U a : v) {
      ones += (a >> i) & 1;
    }
    int lim = int((k >> i) & 1);
    std::array<O, 2> w{};
    for (int small = 0; small <= 1; ++small) {
      if (dp[small]) {
        for (int b = 0; b <= 1; ++b) {
          if (!small && b > lim) {
            continue;
          }
          U diff = b ? U(v.size()) - ones : ones;
          if (diff > ((std::numeric_limits<U>::max() - dp[small]->sum) >> i)) {
            throw std::overflow_error("maximum XOR sum exceeds uint64");
          }
          put(w[small || b < lim], {dp[small]->sum + (diff << i), dp[small]->x | (U(b) << i)});
        }
      }
    }
    dp = w;
  }
  if (dp[1]) {
    put(dp[0], *dp[1]);
  }
  return *dp[0];
}
} // namespace eez::daily
