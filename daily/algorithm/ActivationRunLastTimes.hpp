// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActivationRunLastTimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ActivationRunLastTimes.hpp.html
#pragma once
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> activation_run_last_times(const std::vector<int> &order) {
  if (order.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(order.size());
  std::vector<int> last(n + 1, -1), width(n + 2);
  std::vector<bool> used(n);
  for (int t = 0; t < n; ++t) {
    int j = order[t];
    if (j < 0 || j >= n || used[j]) {
      throw std::invalid_argument("not an activation permutation");
    }
    used[j] = true;
    int p = j + 1, l = width[p - 1], r = width[p + 1];
    if (l) {
      last[l] = t;
    }
    if (r) {
      last[r] = t;
    }
    int len = l + r + 1;
    width[p - l] = len;
    width[p + r] = len;
  }
  if (n) {
    last[n] = n;
  }
  return last;
}
} // namespace eez::daily
