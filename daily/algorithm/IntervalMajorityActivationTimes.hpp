// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalMajorityActivationTimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalMajorityActivationTimes.hpp.html
#pragma once
#include "../data-structure/WaveletMatrix.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int>
interval_majority_activation_times(int n, const std::vector<int> &events,
                                   const std::vector<std::pair<int, int>> &ranges) {
  if (n < 0) {
    throw std::invalid_argument("negative length");
  }
  if (n > std::numeric_limits<int>::max() / 2 ||
      events.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many points or events");
  }
  int q = int(events.size());
  std::vector<int> initial(n, q + 1);
  for (int i = 0; i < q; ++i) {
    int v = events[i];
    if (v < 0 || v >= n) {
      throw std::out_of_range("activation index");
    }
    initial[v] = std::min(initial[v], i + 1);
  }
  WaveletMatrix<int> data(initial);
  std::vector<int> answer;
  answer.reserve(ranges.size());
  for (auto [l, r] : ranges) {
    if (l < 0 || r < l || r > n) {
      throw std::out_of_range("range");
    }
    int t = l == r ? q + 1 : data.kth(l, r, (r - l) / 2);
    answer.push_back(t > q ? -1 : t);
  }
  return answer;
}
} // namespace eez::daily
