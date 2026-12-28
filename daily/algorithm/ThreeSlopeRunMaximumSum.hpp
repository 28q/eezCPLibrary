// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeSlopeRunMaximumSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeSlopeRunMaximumSum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <array>
#include <optional>
namespace eez::daily {
struct ThreeSlopeRun {
  std::int64_t sum;
  int left, peak, trough, end;
};
inline std::optional<ThreeSlopeRun> three_slope_run_maximum_sum(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::array<std::optional<ThreeSlopeRun>, 3> dp{};
  std::optional<ThreeSlopeRun> best;
  for (int i = 1; i < int(a.size()); ++i) {
    decltype(dp) nx{};
    auto take = [&](int u, int v) {
      if (!dp[u]) {
        return;
      }
      auto p = *dp[u];
      p.sum += a[i];
      p.end = i + 1;
      if (u == 0 && v == 1) {
        p.peak = i - 1;
      }
      if (u == 1 && v == 2) {
        p.trough = i - 1;
      }
      if (!nx[v] || nx[v]->sum < p.sum) {
        nx[v] = p;
      }
    };
    if (a[i] > a[i - 1]) {
      nx[0] = ThreeSlopeRun{std::int64_t(a[i]) + a[i - 1], i - 1, -1, -1, i + 1};
      take(0, 0);
      take(1, 2);
      take(2, 2);
    } else if (a[i] < a[i - 1]) {
      take(0, 1);
      take(1, 1);
    }
    dp = nx;
    if (dp[2] && (!best || best->sum < dp[2]->sum)) {
      best = dp[2];
    }
  }
  return best;
}
} // namespace eez::daily
