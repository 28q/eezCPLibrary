// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedFixedSpanCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFixedSpanCoverage.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct FixedSpanCoverage {
  std::int64_t weight;
  std::vector<int> starts;
};
inline FixedSpanCoverage weighted_fixed_span_coverage(std::vector<std::pair<int, int>> points,
                                                      std::int64_t width, int budget) {
  using I = std::int64_t;
  if (width < 0 || budget < 0) {
    throw std::invalid_argument("negative span or segment budget");
  }
  if (points.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many locations");
  }
  std::sort(points.begin(), points.end());
  std::vector<int> x;
  std::vector<I> w;
  for (auto [p, g] : points) {
    if (g < 0) {
      throw std::invalid_argument("negative reward");
    }
    if (x.empty() || x.back() != p) {
      x.push_back(p);
      w.push_back(0);
    }
    w.back() += g;
  }
  int n = int(x.size()), k = std::min(n, budget);
  std::vector<I> pref(n + 1), dp(n + 1);
  std::vector<int> next(n);
  for (int i = 0, j = 0; i < n; ++i) {
    pref[i + 1] = pref[i] + w[i];
    while (j < n && I(x[j]) - x[i] <= width) {
      ++j;
    }
    next[i] = j;
  }
  std::vector<std::vector<bool>> pick(k, std::vector<bool>(n));
  for (int t = 0; t < k; ++t) {
    std::vector<I> z(n + 1);
    for (int i = n - 1; i >= 0; --i) {
      I take = pref[next[i]] - pref[i] + dp[next[i]];
      if (take > z[i + 1]) {
        pick[t][i] = true;
        z[i] = take;
      } else {
        z[i] = z[i + 1];
      }
    }
    dp.swap(z);
  }
  FixedSpanCoverage q{dp[0], {}};
  for (int t = k - 1, i = 0; t >= 0 && i < n;) {
    if (!pick[t][i]) {
      ++i;
    } else {
      q.starts.push_back(x[i]);
      i = next[i];
      --t;
    }
  }
  return q;
}
} // namespace eez::daily
