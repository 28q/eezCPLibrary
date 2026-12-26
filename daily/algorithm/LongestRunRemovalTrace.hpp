#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestRunRemovalTrace.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestRunRemovalTrace.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct LongestRunRemoval {
  int first, value, count;
};
inline std::vector<LongestRunRemoval> longest_run_removal_trace(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<LongestRunRemoval> g;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (!g.empty() && g.back().value == a[i]) {
      ++g.back().count;
    } else {
      g.push_back({i, a[i], 1});
    }
  }
  int n = (int)g.size();
  std::vector<int> prev(n), next(n);
  std::set<std::pair<int, int>> ord;
  for (int i = 0; i < n; ++i) {
    prev[i] = i - 1;
    next[i] = i + 1;
    ord.emplace(-g[i].count, i);
  }
  std::vector<LongestRunRemoval> out;
  while (!ord.empty()) {
    int i = ord.begin()->second;
    ord.erase(ord.begin());
    out.push_back(g[i]);
    int l = prev[i], r = next[i];
    if (l >= 0) {
      next[l] = r;
    }
    if (r < n) {
      prev[r] = l;
    }
    if (l >= 0 && r < n && g[l].value == g[r].value) {
      ord.erase({-g[l].count, l});
      ord.erase({-g[r].count, r});
      g[l].count += g[r].count;
      next[l] = next[r];
      if (next[r] < n) {
        prev[next[r]] = l;
      }
      ord.emplace(-g[l].count, l);
    }
  }
  return out;
}
} // namespace eez::daily
