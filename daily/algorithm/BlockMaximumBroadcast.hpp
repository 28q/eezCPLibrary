#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockMaximumBroadcast.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockMaximumBroadcast.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MaximumBroadcastPlan {
  std::int64_t sum;
  std::vector<int> ends;
};
inline MaximumBroadcastPlan block_maximum_broadcast(const std::vector<int> &a, int limit) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (limit <= 0) {
    throw std::invalid_argument("nonpositive limit");
  }
  int n = static_cast<int>(a.size());
  std::vector<std::int64_t> d(n + 1);
  std::vector<int> prev(n + 1);
  for (int r = 1; r <= n; ++r) {
    d[r] = std::numeric_limits<std::int64_t>::min();
    int mx = std::numeric_limits<int>::min();
    for (int j = r - 1; j >= std::max(0, r - limit); --j) {
      mx = std::max(mx, a[j]);
      auto v = d[j] + std::int64_t(mx) * (r - j);
      if (v > d[r]) {
        d[r] = v;
        prev[r] = j;
      }
    }
  }
  std::vector<int> out;
  for (int r = n; r; r = prev[r]) {
    out.push_back(r);
  }
  std::reverse(out.begin(), out.end());
  return {d[n], out};
}
} // namespace eez::daily
