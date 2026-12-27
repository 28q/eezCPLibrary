// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTargetSumShortestRanges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTargetSumShortestRanges.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::array<std::pair<int, int>, 2>>
two_target_sum_shortest_ranges(const std::vector<int> &a, std::int64_t target) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  using P = std::pair<int, int>;
  int n = int(a.size());
  P none{-1, n + 1};
  std::vector<P> best(n + 1, none);
  std::map<I, int> last{{0, 0}};
  std::optional<std::array<P, 2>> ans;
  int len = n + 1;
  I s = 0;
  for (int i = 1; i <= n; ++i) {
    s += a[i - 1];
    best[i] = best[i - 1];
    if (!(target > 0 && s < std::numeric_limits<I>::min() + target) &&
        !(target < 0 && s > std::numeric_limits<I>::max() + target)) {
      auto q = last.find(s - target);
      if (q != last.end()) {
        int l = q->second;
        int prior = best[l].second - best[l].first;
        if (best[l].first >= 0 && prior + i - l < len) {
          len = prior + i - l;
          ans = std::array<P, 2>{best[l], P{l, i}};
        }
        if (i - l < best[i].second - best[i].first) {
          best[i] = {l, i};
        }
      }
    }
    last[s] = i;
  }
  return ans;
}
} // namespace eez::daily
