// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoQuotaSensorCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoQuotaSensorCover.hpp.html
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
struct SensorCoverType {
  int length, price, stock;
};
struct SensorCoverResult {
  std::int64_t cost;
  int first, second;
};
inline std::optional<SensorCoverResult>
two_quota_sensor_cover(const std::vector<int> &a, SensorCoverType first, SensorCoverType second) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (auto s : {first, second}) {
    if (s.length <= 0 || s.price < 0 || s.stock < 0) {
      throw std::invalid_argument("invalid sensor");
    }
  }
  bool flip = first.stock > second.stock;
  if (flip) {
    std::swap(first, second);
  }
  if (first.stock > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("inventory too large");
  }
  using I = std::int64_t;
  I inf = I(second.stock) + 1;
  std::vector<I> dp(first.stock + 1, inf);
  dp[0] = 0;
  for (int L : a) {
    if (L < 0) {
      throw std::invalid_argument("negative length");
    }
    std::vector<I> next(dp.size(), inf);
    for (int used = 0; used <= first.stock; ++used) {
      if (dp[used] < inf) {
        int cap = int(std::min<I>(first.stock - used, (I(L) + first.length - 1) / first.length));
        for (int k = 0; k <= cap; ++k) {
          I rem = std::max<I>(0, I(L) - I(k) * first.length);
          I need = (rem + second.length - 1) / second.length;
          next[used + k] = std::min(next[used + k], dp[used] + need);
        }
      }
    }
    dp.swap(next);
  }
  std::optional<SensorCoverResult> best;
  for (int k = 0; k <= first.stock; ++k) {
    if (dp[k] < inf) {
      I c = I(k) * first.price + dp[k] * second.price;
      if (!best || c < best->cost) {
        int j = int(dp[k]);
        best = flip ? SensorCoverResult{c, j, k} : SensorCoverResult{c, k, j};
      }
    }
  }
  return best;
}
} // namespace eez::daily
