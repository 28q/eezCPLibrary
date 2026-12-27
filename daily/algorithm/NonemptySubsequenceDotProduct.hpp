// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptySubsequenceDotProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptySubsequenceDotProduct.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t> nonempty_subsequence_dot_product(const std::vector<int> &a,
                                                                    const std::vector<int> &b) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (b.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty() || b.empty()) {
    return std::nullopt;
  }
  if (a.size() < b.size()) {
    return nonempty_subsequence_dot_product(b, a);
  }
  using I = std::int64_t;
  constexpr I neg = std::numeric_limits<I>::min();
  std::vector<I> dp(b.size() + 1, neg);
  for (int x : a) {
    I diag = neg;
    for (std::size_t j = 1; j <= b.size(); ++j) {
      I prev = dp[j], p = I(x) * b[j - 1], v = std::max<I>(0, diag);
      if (p > 0 && v > std::numeric_limits<I>::max() - p) {
        throw std::overflow_error("dot product");
      }
      dp[j] = std::max({dp[j], dp[j - 1], v + p});
      diag = prev;
    }
  }
  return dp.back();
}
} // namespace eez::daily
