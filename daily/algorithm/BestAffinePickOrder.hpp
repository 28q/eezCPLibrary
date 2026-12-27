// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAffinePickOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestAffinePickOrder.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t> best_affine_pick_order(std::vector<std::pair<int, int>> a,
                                                          int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative count");
  }
  for (auto [u, v] : a) {
    if (u < 1 || v < 0) {
      throw std::invalid_argument("invalid affine function");
    }
  }
  if (k > (int)a.size()) {
    return std::nullopt;
  }
  using I = std::int64_t;
  using U = std::uint64_t;
  std::sort(a.begin(), a.end(), [](auto f, auto g) {
    bool id1 = f.first == 1 && !f.second, id2 = g.first == 1 && !g.second;
    if (id1 != id2) {
      return id1;
    }
    return I(f.second) * (g.first - 1) > I(g.second) * (f.first - 1);
  });
  const U cap = U(std::numeric_limits<I>::max()) + 1;
  std::vector<U> dp(k + 1);
  dp[0] = 1;
  int used = 0;
  for (auto [m, b] : a) {
    ++used;
    for (int j = std::min(k, used); j > 0; --j) {
      U v = dp[j - 1];
      if (!v) {
        continue;
      }
      U z = v > (cap - U(b)) / U(m) ? cap : v * U(m) + U(b);
      dp[j] = std::max(dp[j], z);
    }
  }
  if (dp[k] >= cap) {
    throw std::overflow_error("composition result");
  }
  return I(dp[k]);
}
} // namespace eez::daily
