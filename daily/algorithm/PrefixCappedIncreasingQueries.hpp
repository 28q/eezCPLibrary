// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixCappedIncreasingQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixCappedIncreasingQueries.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int>
prefix_capped_increasing_queries(const std::vector<int> &a,
                                 const std::vector<std::pair<int, int>> &queries) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (queries.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many queries");
  }
  int n = (int)a.size();
  std::vector<std::vector<int>> bucket(n + 1);
  for (int i = 0; i < (int)queries.size(); ++i) {
    int r = queries[i].first;
    if (r < 0 || r > n) {
      throw std::out_of_range("prefix length");
    }
    bucket[r].push_back(i);
  }
  std::vector<int> tail, out(queries.size());
  for (int i = 0; i <= n; ++i) {
    if (i) {
      int x = a[i - 1];
      auto it = std::lower_bound(tail.begin(), tail.end(), x);
      if (it == tail.end()) {
        tail.push_back(x);
      } else {
        *it = x;
      }
    }
    for (int j : bucket[i]) {
      out[j] = int(std::upper_bound(tail.begin(), tail.end(), queries[j].second) - tail.begin());
    }
  }
  return out;
}
} // namespace eez::daily
