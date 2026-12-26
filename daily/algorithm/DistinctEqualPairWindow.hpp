#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctEqualPairWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctEqualPairWindow.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<int, int> distinct_equal_pair_window(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::pair<int, int> best{0, 0};
  int n = static_cast<int>(a.size());
  for (int s = 0; s < 2; ++s) {
    std::map<int, int> last;
    int l = s;
    for (int i = s; i + 1 < n; i += 2) {
      if (a[i] != a[i + 1]) {
        l = i + 2;
        continue;
      }
      auto it = last.find(a[i]);
      if (it != last.end()) {
        l = std::max(l, it->second + 2);
      }
      last[a[i]] = i;
      int len = i + 2 - l, old = best.second - best.first;
      if (len > old || (len == old && l < best.first)) {
        best = {l, i + 2};
      }
    }
  }
  return best;
}
} // namespace eez::daily
