// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentIncreasingRunPair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentIncreasingRunPair.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AdjacentIncreasingRuns {
  int left, length;
};
inline AdjacentIncreasingRuns adjacent_increasing_run_pair(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  AdjacentIncreasingRuns out{0, 0};
  int n = (int)a.size(), previous = 0;
  for (int l = 0; l < n;) {
    int r = l + 1;
    while (r < n && a[r - 1] < a[r]) {
      ++r;
    }
    int len = r - l, k = std::min(len, previous);
    if (k > out.length) {
      out = {l - k, k};
    }
    if (len / 2 > out.length) {
      out = {l, len / 2};
    }
    previous = len;
    l = r;
  }
  return out;
}
} // namespace eez::daily
