// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPickWeightOptimum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPickWeightOptimum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PeriodicPickOptimum {
  std::int64_t score;
  std::vector<int> indices;
};
inline PeriodicPickOptimum periodic_pick_weight_optimum(const std::vector<int> &a,
                                                        const std::vector<int> &w) {
  using I = std::int64_t;
  if (w.empty()) {
    throw std::invalid_argument("nonempty phase list required");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2) ||
      w.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("table too large");
  }
  I m = 0;
  for (int x : w) {
    m = std::max(m, x >= 0 ? I(x) : -I(x));
  }
  if (m && a.size() > std::size_t(2147483648ULL / std::uint64_t(m))) {
    throw std::length_error("score not ensured to fit int64");
  }
  int n = int(a.size()), k = int(w.size());
  std::vector<std::optional<I>> dp(k);
  dp[0] = 0;
  std::vector<std::vector<bool>> use(n, std::vector<bool>(k));
  for (int i = 0; i < n; ++i) {
    auto t = dp;
    for (int j = 0; j < k; ++j) {
      if (dp[j]) {
        int s = j + 1 == k ? 0 : j + 1;
        I v = *dp[j] + I(a[i]) * w[j];
        if (!t[s] || v > *t[s]) {
          t[s] = v;
          use[i][s] = true;
        }
      }
    }
    dp.swap(t);
  }
  int j = 0;
  for (int s = 1; s < k; ++s) {
    if (dp[s] && *dp[s] > *dp[j]) {
      j = s;
    }
  }
  PeriodicPickOptimum out{*dp[j], {}};
  for (int i = n; i-- > 0;) {
    if (use[i][j]) {
      out.indices.push_back(i);
      j = j ? j - 1 : k - 1;
    }
  }
  std::reverse(out.indices.begin(), out.indices.end());
  return out;
}
} // namespace eez::daily
