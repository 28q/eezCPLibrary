// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumInteriorPeaksByRaises.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumInteriorPeaksByRaises.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <utility>
namespace eez::daily {
struct InteriorPeakRaises {
  std::int64_t cost = 0;
  std::vector<int> peaks;
  std::vector<std::int64_t> raises;
};
inline InteriorPeakRaises maximum_interior_peaks_by_raises(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  using I = std::int64_t;
  using P = std::pair<int, I>;
  std::vector<P> dp(n + 2);
  std::vector<bool> take(n);
  auto cost = [&](int i) { return std::max<I>(0, 1 + I(std::max(a[i - 1], a[i + 1])) - a[i]); };
  for (int i = n - 2; i >= 1; --i) {
    P t = dp[i + 2];
    ++t.first;
    t.second -= cost(i);
    if (t > dp[i + 1]) {
      dp[i] = t;
      take[i] = true;
    } else {
      dp[i] = dp[i + 1];
    }
  }
  InteriorPeakRaises res;
  for (int i = 1; i + 1 < n; ++i) {
    if (take[i]) {
      res.peaks.push_back(i);
      res.raises.push_back(cost(i));
      res.cost += cost(i);
      ++i;
    }
  }
  return res;
}
} // namespace eez::daily
