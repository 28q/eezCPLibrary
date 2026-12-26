// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingWeightedSubarrayChain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingWeightedSubarrayChain.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t alternating_weighted_subarray_chain(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  if (k < 0 || k > (int)a.size()) {
    throw std::invalid_argument("invalid number of segments");
  }
  if (!k) {
    return 0;
  }
  I cap = std::numeric_limits<I>::max() / k;
  for (I x : a) {
    I v = x < 0 ? -x : x;
    if (v > cap) {
      throw std::overflow_error("weighted absolute sum");
    }
    cap -= v;
  }
  constexpr I dead = std::numeric_limits<I>::min();
  std::vector<I> stop(k + 1, dead), best(k + 1, dead);
  best[0] = 0;
  int i = 0;
  for (I x : a) {
    ++i;
    for (int j = std::min(k, i); j > 0; --j) {
      I v = std::max(stop[j], best[j - 1]);
      if (v != dead) {
        I w = (j % 2 ? 1 : -1) * (k - j + 1);
        stop[j] = v + x * w;
        best[j] = std::max(best[j], stop[j]);
      }
    }
  }
  return best[k];
}
} // namespace eez::daily
