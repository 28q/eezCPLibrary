// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayValueGapComponents.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayValueGapComponents.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t subarray_value_gap_components(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  std::map<I, int> last;
  auto pos = [&](I x) {
    auto it = last.find(x);
    return it == last.end() ? -1 : it->second;
  };
  I comps = 0, ans = 0;
  for (int r = 0; r < (int)a.size(); ++r) {
    I x = a[r];
    int p = pos(x);
    comps += r - p;
    comps -= std::max(0, pos(x - 1) - p);
    comps -= std::max(0, pos(x + 1) - p);
    I add = comps - (r + 1);
    if (ans > std::numeric_limits<I>::max() - add) {
      throw std::overflow_error("imbalance sum");
    }
    ans += add;
    last[x] = r;
  }
  return ans;
}
} // namespace eez::daily
