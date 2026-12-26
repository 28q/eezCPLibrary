// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSubsequenceRunExtremes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSubsequenceRunExtremes.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<int, int> two_subsequence_run_extremes(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return {0, 0};
  }
  using P = std::pair<int, std::int64_t>;
  using I = std::int64_t;
  const I empty = std::numeric_limits<I>::min();
  std::map<I, std::pair<int, int>> states{{empty, {0, 0}}};
  std::set<P> low{{0, empty}}, high{{0, empty}};
  int offset = 1;
  for (int i = 1; i < (int)a.size(); ++i) {
    I x = a[i], prev = a[i - 1];
    int mn = std::numeric_limits<int>::max(), mx = std::numeric_limits<int>::min();
    auto it = states.find(x);
    if (it != states.end()) {
      mn = it->second.first;
      mx = it->second.second;
    }
    auto l = low.begin();
    if (l->second == x) {
      ++l;
    }
    if (l != low.end()) {
      mn = std::min(mn, l->first + 1);
    }
    auto r = high.rbegin();
    if (r->second == x) {
      ++r;
    }
    if (r != high.rend()) {
      mx = std::max(mx, r->first + 1);
    }
    int add = (prev != x);
    offset += add;
    mn -= add;
    mx -= add;
    auto f = states.find(prev);
    if (f != states.end()) {
      auto [u, v] = f->second;
      low.erase({u, prev});
      high.erase({v, prev});
      mn = std::min(mn, u);
      mx = std::max(mx, v);
    }
    states[prev] = {mn, mx};
    low.emplace(mn, prev);
    high.emplace(mx, prev);
  }
  return {offset + low.begin()->first, offset + high.rbegin()->first};
}
} // namespace eez::daily
