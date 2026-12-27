// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfThresholdRemovalRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HalfThresholdRemovalRounds.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct HalfThresholdRemovalPlan {
  int rounds, individual;
};
inline HalfThresholdRemovalPlan half_threshold_removal_rounds(std::vector<int> a, int k) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many heights");
  }
  int n = int(a.size());
  if (k < 0 || k > n) {
    throw std::invalid_argument("invalid removal budget");
  }
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("nonpositive height");
    }
  }
  std::sort(a.begin(), a.end());
  std::vector<int> p(n), v(n + 1);
  int l = 0;
  for (int i = 0; i < n; ++i) {
    while (l < i && a[l] <= a[i] / 2) {
      ++l;
    }
    p[i] = l;
    v[i + 1] = i + 1;
  }
  int t = 0;
  while (v[n] > k) {
    std::vector<int> w(n + 1);
    for (int i = 1; i <= n; ++i) {
      w[i] = std::min(w[i - 1] + 1, v[p[i - 1]]);
    }
    v.swap(w);
    ++t;
  }
  return {t, v[n]};
}
} // namespace eez::daily
